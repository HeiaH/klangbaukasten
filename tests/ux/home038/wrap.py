# SPDX-License-Identifier: MPL-2.0
from pathlib import Path
import sys,os,base64
assets=Path(__file__).resolve().parent
here=Path(sys.argv[1]).resolve()
os.chdir(here/'src')
sys.path.insert(0,'tools')
import shroom_offline
emu=Path('app/build/emu')
w=emu/'worklet.js'
s=w.read_text()
if 'midKeys:' not in s:
 assert 'dimKeys: ex.web_dim_keys()' in s
 w.write_text(s.replace('dimKeys: ex.web_dim_keys()', 'homePage: ex.web_home_page(), midKeys: ex.web_mid_keys() >>> 0, dimKeys: ex.web_dim_keys()'))
s=w.read_text()
if 'web_two_basses' not in s:
 assert 'this.ex.web_boot();' in s
 w.write_text(s.replace('this.ex.web_boot();','this.ex.web_boot(); if(m.twoBass) this.ex.web_two_basses();'))
own=emu/'app_own.js'
own.write_text(own.read_text().replace("  moveStore();","  // Isolated session, no localStorage migration."))
shroom_offline.installer=lambda *args:None
shroom_offline.bundle(here,here/'offline')
p=(here/'offline/shroom-emulator.html').read_text()
p=p.replace('SHROOM Next in the browser','SHROOM NEXT · HOME 0.4.38 · Bedienprobe').replace('shroom-next-emu-', 'home-study-038-').replace('shroom-next-legacy-store','home-study-038-backup')
p=p.replace('store: loadStore(), master','store: {}, twoBass: location.search==="?bass=2", master').replace('if (m.store) saveStore(m.store);','').replace('let master = 2800;', 'let master = 1350;')
p=p.replace('function blitScreen() {','''function blitScreen() {
  if(window.emuLast) $("zoom").getContext("2d").drawImage(lcd,0,0);
''')
p=p.replace('window.emuLast = m;', '''window.emuLast = m;
   for(const i of BLACK_K) keys[i].g.classList.toggle("medium",!!(m.midKeys & (1<<i)));
   $("panel").classList.toggle("overview",m.homePage===1 || m.homePage===2);
   $("zoom").getContext("2d").drawImage(lcd,0,0);
   if($("lab").dataset.page!=String(m.homePage)){
     $("lab").dataset.page=m.homePage;
     $("step").textContent=["Instrument","HOME eingerastet","HOME gehalten","Vorschau"][m.homePage];
     $("hint").textContent=["Halte HOME bis „Release HOME“ und lass los. Dann sind die vier Bereiche wieder da.","Dreh einen Regler oder wähle T1 bis T8. Pulsierende Tasten zeigen passende Spuren.","Für die Bereichswahl loslassen, sobald „Release HOME“ erscheint. Gehalten setzt der Regler Werte zurück.","SEL übernimmt die Änderung. HOME bricht ab."][m.homePage];
     for(const b of document.querySelectorAll(".route")) b.disabled=m.homePage!==1;
   }''')
p=p.replace('Switch on</button>', 'Probe starten</button>')
p=p.replace('const screenEl =', '''BLACK_K.forEach((key,i)=>{
  const g=keys[key].g,face=g.querySelector(".keyface");
  const x=+face.getAttribute("x")+face.getAttribute("width")/2;
  const text=document.createElementNS("http://www.w3.org/2000/svg","text");
  text.setAttribute("class","home-mark");
  text.setAttribute("x",x); text.setAttribute("y",332); text.setAttribute("text-anchor","middle");
  text.textContent=i<8 ? "T"+(i+1) : ["COPY","PASTE","DUP"][i-8]; g.append(text);
});
for(const b of document.querySelectorAll(".route")) {
  b.onclick=()=>{if(node && window.emuLast?.homePage===1) {const knob=knobs["KNOB"+b.dataset.k]; knob.hit.focus({preventScroll:true}); turn(knob,1);}};
}
$("againLab").onclick=()=>location.reload();
const twoBass=location.search==="?bass=2";
$("demoLink").textContent=twoBass ? "Standardprobe öffnen" : "Zwei Bassspuren ausprobieren";
$("demoLink").href=twoBass ? "?bass=1" : "?bass=2";
if (twoBass) $("hint").textContent="Probe starten und K2 wählen. T1 bleibt hell. T2 und T3 pulsieren zur Auswahl.";
const screenEl =''')
p=p.replace('</head>',(assets/'theme.html').read_text()+'</head>')
p=p[:p.index('<header>')]+(assets/'intro.html').read_text()+p[p.index('<div class="devicebox">'):]
p=p.replace('id="panel-keys"', 'id="panel-keys"')
j=p.index('</div>\n</div>',p.index('id="go"'))+len('</div>\n</div>')
p=p[:j]+'''</section><div class="legend"><span>Obere Tasten</span><i></i> Hier <i></i> Belegt <i></i> Leer / stumm <i></i> Gesperrt <a id="demoLink" href="?bass=2">Zwei Bassspuren ausprobieren</a></div>
<p class="labnote">Mit dem Mausrad drehen oder am Regler ziehen. Die vier farbigen Felder unter der Vergrößerung simulieren je einen Drehschritt. Bei B9–B11 und W5 die HOME-Karte beachten. Die Probe enthält zwei kurze Figuren auf T2 und T5. Neuladen verwirft Änderungen.</p>'''+p[j:]
p=p.replace('id="panel-keys"', 'id="panel-keys" hidden')
p=p.replace('id="reset"','id="reset" hidden').replace('id="cpu"','id="cpu" hidden')
poster=here/'poster.png'
if not poster.exists(): poster=here/'check/demo.png'
p=p.replace('POSTER', 'data:image/png;base64,'+base64.b64encode(poster.read_bytes()).decode())
dest=Path(sys.argv[2])
dest.mkdir(exist_ok=True)
(dest/'index.html').write_text(p)
