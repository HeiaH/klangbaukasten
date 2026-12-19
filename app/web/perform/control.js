// SPDX-License-Identifier: MPL-2.0
const $=id=>document.getElementById(id);
const panel=fm1Panel($('panel')), ctx=$('display').getContext('2d');
const scenes=['01 Groove','02 Break','03 Peak'], names=['Build','Space','Move','Fill'];
const effects=['Mute','Warble','Stutter','Pan','Repeat','Octave','Echo','Build','Chop','Floor','Ring','Jumble'];
const throws=Array.from({length:24},(_,i)=>(i<12?'Drum ':'Melodie ')+effects[i%12]);
const destinations=['Drum-Filter','T2 Basspegel %','T3 Delay','T4 Delay','T3 Cutoff','T3 Resonanz','T1 Snare Reverb','T4 Cutoff'];
const defaults=[
  [0,0,45],[0,1,-85,-1,true],[1,2,68],[1,3,44],[2,4,50],[2,5,26],[2,7,32],[3,6,74,7],[22,2,22]
].map(([src,dest,amount,gate=-1,late=false])=>({src,dest,amount,gate,late}));
let routes=structuredClone(defaults),ac,node,volume=70,busy=false;
let state={scene:0,next:1,playing:false,armed:false,keys:[],step:0,back:false,goal:[0,0,0,0],values:[0,0,0,0]};
const post=(type,arg={})=>node?.port.postMessage({type,...arg});
function select(options,index,label,onChange) {
  const box=document.createElement('select');
  box.setAttribute('aria-label',label);
  options.forEach(s=>box.add(new Option(s)));
  box.selectedIndex=index;
  box.onchange=()=>onChange(box.selectedIndex);
  return box;
}
function edit() {
  $('routes').replaceChildren();
  routes.forEach((r,i)=>{
    const row=document.createElement('div');
    row.className='route';
    const assign=(name,v)=>{r[name]=v;post('route',{routes});};
    const amount=document.createElement('input');
    Object.assign(amount,{type:'number',min:-100,max:100,value:r.amount,title:'Stärke −100 bis 100'});
    amount.setAttribute('aria-label','Stärke');
    amount.onchange=()=>assign('amount',Number(amount.value=Math.min(100,Math.max(-100,Math.round(Number(amount.value))))));
    const del=document.createElement('button');
    del.textContent='×';del.title='Verbindung löschen';
    del.onclick=()=>{routes.splice(i,1); edit();};
    row.append(select([...names,...throws],r.src,'Quelle',v=>assign('src',v)),
      select(['Ohne Taste',...throws],r.gate+1,'Nur bei gehaltener Taste',v=>assign('gate',v-1)),
      select(destinations,r.dest,'Ziel',v=>assign('dest',v)),amount,
      select(['Linear','Spät'],+r.late,'Kurve',v=>assign('late',!!v)),del);
    $('routes').append(row);
  });
  $('add').disabled=routes.length>=16;
  post('route',{routes});
}
$('add').onclick=()=>{routes.push({...defaults[0],amount:0});edit();};
$('reset').onclick=()=>{routes=structuredClone(defaults);edit();};
edit();
const held=new Map();
const angle=(k,v)=>k.ind.setAttribute('transform',`rotate(${v} ${k.x} ${k.y})`);
const clamp=v=>Math.min(100,Math.max(0,v));
const colors=()=>getComputedStyle(document.documentElement);
let lastMacro=0, showUntil=0;
function macro(i,n){
  if(state.back)return;
  lastMacro=i;showUntil=performance.now()+1650;
  state.goal[i]=clamp(n);
  post('macro',{i,n:state.goal[i]});
  if(!node){state.values[i]=state.goal[i];paint();}
}
names.forEach((name,i)=>{
  const label=document.createElement('label');
  label.innerHTML=`${name}<input type="range" min="0" max="100" value="0" id="m${i}"><output id="v${i}"></output>`;
  $('macros').append(label);
  $('m'+i).onpointerup=e=>e.target.blur();
  $('m'+i).oninput=e=>macro(i,+e.target.value);
  panel.knobs['KNOB'+(i+1)].g.querySelector('text').textContent=name.toUpperCase();
});
scenes.forEach((name,i)=>$('target').add(new Option(name,i)));
function target(n){
  if(state.armed || n===state.scene)return;
  $('target').blur();state.next=n;post('target',{n});paint();
}
$('target').onchange=e=>target(+e.target.value);
function stepTarget(d){
  let n=state.next;
  do n=(n+3+Math.sign(d))%3;while(n===state.scene);
  target(n);
}
async function play(){
  if(busy)return;
  if(node){await ac.resume();post('play');return;}
  busy=true;$('go').disabled=true;$('hint').textContent='Audio wird vorbereitet …';
  try{
    ac=new AudioContext({sampleRate:44100,latencyHint:'interactive'});
    await ac.resume();
    const bytes=s=>Uint8Array.from(atob(s),x=>x.charCodeAt(0));
    const module=await WebAssembly.compile(bytes(wasm64));
    await ac.audioWorklet.addModule('data:text/javascript;base64,'+worklet64);
    node=new AudioWorkletNode(ac,'shroom-set',{numberOfInputs:0,numberOfOutputs:1,outputChannelCount:[2],
      processorOptions:{module,image:bytes(demo64)}});
    node.onprocessorerror=()=>{$('hint').textContent='Audiofehler · Seite neu laden';};
    node.port.onmessage=e=>{state=e.data;paint();};
    node.connect(ac.destination);
    post('route',{routes});post('target',{n:state.next});post('volume',{volume});
    state.goal.forEach((n,i)=>post('macro',{i,n}));
    post('play');
  }catch(e){$('hint').textContent='Audiofehler · '+e.message.slice(0,100);console.error(e);await ac?.close();node=null;}
  finally{busy=false;$('go').disabled=false;}
}
$('go').onclick=play;
function press(id,k){
  if(held.has(id))return;
  if(!node){$('hint').textContent='Zuerst ▶ Start drücken';return;}
  if(k>=24){post('key',{k,on:true});return;}
  if(![...held.values()].includes(k))post('key',{k,on:true});
  held.set(id,k);
}
function up(id){
  const k=held.get(id);held.delete(id);
  if(k!==undefined && ![...held.values()].includes(k))post('key',{k,on:false});
}
function clear(){held.clear();post('release');}
window.addEventListener('blur',clear);
document.addEventListener('visibilitychange',()=>{if(document.hidden)clear();});
['back','cancel','drop'].forEach((id,i)=>{$(id).onclick=()=>press(id,24+i);});
const keymap={ArrowLeft:24,ArrowDown:25,ArrowRight:26};
[...'QWERTYUASDFGHJ'].forEach((c,i)=>keymap['Key'+c]=PANEL_WHITE_K[i]);
[...'1234567890'].forEach((c,i)=>keymap['Digit'+c]=PANEL_BLACK_K[i]);
window.addEventListener('keydown',e=>{
  if(e.code==='Escape'){clear();post('panic');return;}
  if(e.ctrlKey||e.altKey||e.metaKey||e.target.closest('details,select,input[type=number]'))return;
  if(e.target.type==='range' && e.code.startsWith('Arrow') && e.target.matches(':focus-visible'))return;
  if(e.code==='Space'||Object.hasOwn(keymap,e.code)){
    e.preventDefault();
    if(!e.repeat)e.code==='Space'?play():press(e.code,keymap[e.code]);
  }
});
window.addEventListener('keyup',e=>up(e.code));
function rotate(k,delta){
  if(k.role==='master'){volume=clamp(volume+delta);post('volume',{volume});angle(k,volume*2.7-135);}
  else if(k.role===2)stepTarget(delta);
  else macro(k.role-3,state.goal[k.role-3]+delta);
}
for(const k of Object.values(panel.knobs)){
  if([0,1].includes(k.role)){k.g.classList.add('cold');continue;}
  k.g.classList.add('live');
  k.g.onwheel=e=>{e.preventDefault();rotate(k,e.deltaY<0?3:-3);};
  let y;
  k.g.onpointerdown=e=>{k.g.setPointerCapture(e.pointerId);y=e.clientY;};
  k.g.onpointermove=e=>{
    if(!k.g.hasPointerCapture(e.pointerId))return;
    const dy=y-e.clientY;
    if(Math.abs(dy)>=(k.role===2?24:1)){rotate(k,Math.round(dy));y=e.clientY;}
  };
}
angle(panel.knobs.MASTER,volume*2.7-135);
for(const b of panel.buttons){
  if(b.bit===PANEL_BTN.PLAY){b.g.classList.add('live');b.g.onclick=play;}
  else b.g.classList.add('cold');
}
panel.keys.forEach(({g},k)=>{
  const rect=g.querySelector('rect'),black=rect.classList.contains('black');
  const {x,y,width,height}=rect.getBBox();
  const cmd=k>=24;
  const name=cmd?['BACK','CANCEL','DROP'][k-24]:effects[k%12].toUpperCase();
  const tag=panel.text(g,x+width/2,y+height/2,name,13);
  tag.setAttribute('class','keytag'+(black&&!cmd?' blacktag':''));
  tag.setAttribute('transform',`rotate(-90 ${x+width/2} ${y+height/2}) translate(0 5)`);
  g.classList.add('live');if(cmd)g.classList.add('command');if(k===26)g.classList.add('drop');
  g.setAttribute('aria-label',cmd?name:throws[k]);g.dataset.key=k;
  g.onpointerdown=e=>{e.preventDefault();g.setPointerCapture(e.pointerId);press(e.pointerId,k);};
  g.onlostpointercapture=e=>up(e.pointerId);
  g.onpointerup=g.onpointercancel=e=>up(e.pointerId);
});
panel.text($('panel'),239,335,'D R U M S',14);
panel.text($('panel'),641,335,'M E L O D Y',14);
panel.text($('panel'),892,335,'C U E',14);
panel.text($('panel'),418,309,'S H R O O M',16);
for(let i=0;i<16;i++)$('progress').append(document.createElement('i'));
let palette={},intro=!matchMedia('(prefers-reduced-motion: reduce)').matches;
function theme(){
  document.documentElement.dataset.theme=$('theme').value;
  $('theme').blur();
  const css=colors();
  for(const name of ['a','b','mid','ink','well','line'])palette[name]=css.getPropertyValue('--'+name).trim();
  $('panel').querySelectorAll('.keyface').forEach(el=>el.setAttribute('rx',({Spore:20,Lagune:9,Glut:3})[$('theme').value]));
  try{localStorage.setItem('shroom-lab-theme',$('theme').value);}catch{}
  paint();
}
function text(s,x,y,size,c='ink',align='left'){
  ctx.fillStyle=palette[c];ctx.textAlign=align;ctx.font='bold '+size+'px monospace';ctx.fillText(s,x,y);
}
function rect(x,y,w,h,c){ctx.fillStyle=palette[c];ctx.fillRect(x,y,w,h);}
function screen(){
  const s=state;
  rect(0,0,240,240,'well');
  text('PERFORM',10,24,17,'a');text('128  '+(s.playing?'▶':'■'),229,24,16,'mid','right');
  text(scenes[s.scene].toUpperCase(),9,58,27);
  text('→ '+scenes[s.next].toUpperCase(),10,86,20,s.armed?'b':'mid');
  for(let i=0;i<16;i++)rect(10+i*14,99,11,12,s.playing&&s.step===i?'a':i%4?'line':'mid');
  text(s.back?'BACK':s.armed?'DROP · '+Math.ceil((16-s.step)/4)+' BEATS':s.keys.length?throws[s.keys.at(-1)].toUpperCase():s.playing?'LIVE':'READY',10,137,19,'b');
  names.forEach((name,i)=>{
    const x=10+i*56;
    rect(x,149,48,38,'line');
    const h=Math.round(s.values[i]*.38);
    rect(x,187-h,48,h,'a');text(Math.round(s.values[i]),x+24,208,18,'ink','center');text(name.toUpperCase(),x+24,228,14,'mid','center');
  });
}
function paint(){
  const s=state;
  $('current').textContent=scenes[s.scene];$('target').value=s.next;
  [...$('target').options].forEach((o,i)=>o.disabled=i===s.scene);
  $('target').disabled=s.armed;
  $('go').textContent=s.playing?'■ Stop':'Start';
  $('hint').textContent=s.back?'Zurück zum Groove':s.armed?'Drop in '+Math.ceil((16-s.step)/4)+' Beats':s.playing?'Live · Ziel vorgewählt':'Bereit zum Start';
  const targetNames=performance.now()<showUntil ? routes.filter(r=>r.src===lastMacro)
    .map(r=>destinations[r.dest]+(r.gate<0?'':' × '+throws[r.gate])).join(' · ') : '';
  $('active').textContent=s.keys.map(k=>throws[k]).join(' + ')||targetNames||'24 Throws · 2 Gruppen';
  $('cancel').disabled=!s.armed;$('drop').disabled=s.armed||!s.playing||s.back;
  [...$('progress').children].forEach((p,i)=>p.className=!s.playing?'':s.step===i?'now':i<s.step?'past':'');
  names.forEach((name,i)=>{
    $('m'+i).value=s.back?s.values[i]:s.goal[i];
    $('v'+i).textContent=Math.round(s.values[i])+'%';
    angle(panel.knobs['KNOB'+(i+1)],s.values[i]*2.7-135);
  });
  angle(panel.knobs.PRESETS,(s.next-1)*80);
  panel.lights(s.playing?1<<PANEL_BTN.PLAY:0,s.keys.reduce((n,k)=>n|(1<<k),0));
  if(!intro)screen();
}
$('theme').onchange=theme;
try{const saved=localStorage.getItem('shroom-lab-theme');if(['Spore','Lagune','Glut'].includes(saved))$('theme').value=saved;}catch{}
theme();
if(intro){
  const t=performance.now();
  function boot(now){
    const p=Math.min(1,(now-t)/850);
    if(p===1||node){intro=false;screen();return;}
    rect(0,0,240,240,'well');
    ctx.save();ctx.translate(120,105);ctx.scale(.6+.4*p,.6+.4*p);
    ctx.strokeStyle=palette.a;ctx.lineWidth=6;ctx.lineCap='round';
    ctx.stroke(new Path2D('M-55 0C-50 -65 50 -65 55 0Q0 22 -55 0M-40 -9Q0 -32 40 -9M-14 10L-20 41Q0 49 20 41L14 10M0 10V34'));
    ctx.restore();text('S H R O O M',120,199,22,'ink','center');rect(50,213,140*p,3,'b');
    requestAnimationFrame(boot);
  }
  requestAnimationFrame(boot);
}
