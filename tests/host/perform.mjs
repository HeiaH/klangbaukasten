// SPDX-License-Identifier: MPL-2.0
import fs from 'node:fs';
import assert from 'node:assert/strict';
globalThis.sampleRate=44100;
globalThis.AudioWorkletProcessor=class {port={postMessage:s=>this.state=structuredClone(s)}};
let SetEngine;
globalThis.registerProcessor=(_,c)=>SetEngine=c;
await import('../../app/web/perform/audio.js');
const engine=new SetEngine({processorOptions:{
  module:new WebAssembly.Module(fs.readFileSync('app/build/emu/app.wasm')),
  image:fs.readFileSync('build/perform/set.bkp')
}});
const stereo=[[new Float32Array(128),new Float32Array(128)]];
const run=ms=>{
  let peak=0;
  for(let i=0;i<ms*44.1;i+=128){
    engine.process([],stereo);
    for(const x of stereo[0][0]) peak=Math.max(peak,Math.abs(x));
  }
  console.log(ms,peak,engine.state?.scene,engine.state?.step,engine.state?.armed);
  return peak;
};
const key=(k,on=true)=>engine.input({type:'key',k,on});
engine.input({type:'play'});
assert(run(250)>.005);
engine.input({type:'route',routes:[{src:0,dest:0,amount:45,gate:-1}]});
engine.input({type:'macro',i:0,n:100});
key(7); key(26); run(250);
assert.equal(engine.sent[0],45);
key(25);run(1550);
assert.equal(engine.scene,0);
assert.equal(engine.sent[0],45);
key(26);key(26);run(1100);
assert.equal(engine.scene,0);
run(800);
assert.equal(engine.scene,1);
assert.equal(engine.sent[0],0);
assert.equal(engine.keys.size,0);
engine.input({type:'macro',i:0,n:90});
run(150);key(26);key(24);run(520);
assert.equal(engine.sent[0],0);
run(1550);assert.equal(engine.scene,1);
key(26);run(1900);assert.equal(engine.scene,2);
engine.input({type:'panic'});run(150);assert(!engine.state.playing);

// Compare identical performances. Assert audible changes, not just UI messages.
function capture(dest,keyIndex) {
  const synth=new SetEngine({processorOptions:{
    module:new WebAssembly.Module(fs.readFileSync('app/build/emu/app.wasm')),
    image:fs.readFileSync('build/perform/set.bkp')
  }});
  synth.input({type:'play'});
  if(dest!==null){
    synth.input({type:'route',routes:[{src:0,dest,amount:dest===1?-85:50,gate:-1}]});
    synth.input({type:'macro',i:0,n:100});
  }
  const audio=new Float32Array(128*640);
  for(let i=0;i<640;i++){
    if(i===90 && keyIndex!==undefined) synth.input({type:'key',k:keyIndex,on:true});
    synth.process([],stereo);
    audio.set(stereo[0][0],128*i);
  }
  return audio;
}
const ref=capture(null);
const difference=wave=>Math.sqrt(wave.reduce((sum,x,i)=>sum+(x-ref[i])**2,0)/ref.length);
assert.equal(difference(capture(null)),0);
for(const dest of [0,1,2,3,4,5,6,7,null]) {
  const diff=difference(capture(dest,dest===null?7:undefined));
  console.log('output delta',dest,diff);
  assert(diff>1e-5);
}
