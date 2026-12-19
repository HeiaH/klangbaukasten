// SPDX-License-Identifier: MPL-2.0
// All timing comes from the FM-1 engine. No wall-clock scene timer.
class PerformanceSet extends AudioWorkletProcessor {
  constructor({processorOptions: {module, image}}) {
    super();
    const imports = new Proxy({}, {get: () => () => 0});
    const e = this.e = new WebAssembly.Instance(module, {env:imports, wasi_snapshot_preview1:imports}).exports;
    e._initialize?.();
    e.web_master(3200);
    e.web_boot();
    e.web_render(1024);
    new Uint8Array(e.memory.buffer,e.loom_x_buf(),image.length).set(image);
    if (e.loom_x_restore(image.length) || e.loom_x_open(0)<0 || e.loom_x_scenes()!==7)
      throw Error("Demo project unavailable");
    this.keys = new Set();
    this.values = new Float32Array(4);
    this.goal = [0,0,0,0];
    this.routes = [];
    this.sent = new Int16Array(8);
    this.sum = new Float32Array(8);
    this.next = 1;
    this.scene = 0;
    this.clock = 0;
    this.port.onmessage = ({data:m}) => this.input(m);
  }
  release() {
    for (const k of this.keys) this.e.lab_throw(k,0);
    this.keys.clear();
  }
  reset() {
    this.release();
    this.goal.fill(0);
    this.values.fill(0);
    this.back = 0;
    this.armed = false;
    this.apply();
  }
  input(m) {
    const e = this.e;
    switch(m.type) {
      case 'volume': e.web_master(Math.round(m.volume*40.96)); break;
      case 'play':
        if (this.running) {
          e.lab_cue(this.scene);
          this.reset();
          e.lab_play(0);
        } else e.lab_play(1);
        this.running = !this.running;
        break;
      case 'panic':
        e.lab_cue(this.scene);
        this.reset();
        e.lab_play(0);
        this.running = false;
        break;
      case 'release': this.release(); break;
      case 'target':
        if (!this.armed && m.n!==this.scene) this.next = m.n;
        break;
      case 'route': this.routes = m.routes; break;
      case 'macro':
        if (!this.back) this.goal[m.i] = m.n;
        break;
      case 'key':
        if (m.k<24) {
          if (m.on && !this.back && !this.keys.has(m.k)) {
            this.keys.add(m.k);
            e.lab_throw(m.k,1);
          } else if (!m.on && this.keys.delete(m.k)) e.lab_throw(m.k,0);
        } else if (m.on && m.k===26) {
          if (this.running && !this.armed && !this.back && this.next!==this.scene) {
            this.armed = true;
            e.lab_cue(this.next);
          }
        } else if (m.on) {
          if (this.armed) e.lab_cue(this.scene);
          this.armed = false;
          if (m.k===24) {
            this.release();
            this.back = Math.round(sampleRate*60/128);
            this.goal.fill(0);
          }
        }
        break;
    }
  }
  apply() {
    this.sum.fill(0);
    for (const {src,dest,amount,gate,late} of this.routes) {
      let x = src<4 ? this.values[src]/100 : Number(this.keys.has(src-4));
      if (gate>=0 && !this.keys.has(gate)) x = 0;
      this.sum[dest] += (late ? Math.max(0,2*x-1) : x)*amount;
    }
    for (let i=0;i<8;i++) {
      const v = Math.round(this.sum[i]);
      if (v!==this.sent[i]) this.e.lab_mod(i,this.sent[i]=v);
    }
  }
  process(_,outputs) {
    const e=this.e, out=outputs[0], n=out[0].length;
    const alpha=this.back ? Math.min(1,n/this.back) : Math.min(1,n/(sampleRate*.018));
    for (let i=0;i<4;i++) this.values[i]+=(this.goal[i]-this.values[i])*alpha;
    if (this.back) this.back=Math.max(0,this.back-n);
    this.apply();
    e.web_render(n);
    const state=e.lab_state(), sc=state&255;
    if (this.scene!==sc) {
      this.scene=sc;
      this.next=(sc+1)%3;
      this.reset();
    }
    out[0].set(new Float32Array(e.memory.buffer,e.web_out_l(),n));
    out[1].set(new Float32Array(e.memory.buffer,e.web_out_r(),n));
    if ((this.clock+=n)>=sampleRate/40) {
      this.clock=0;
      this.port.postMessage({scene:sc,next:this.next,armed:!!this.armed,step:(state>>9)&15,
        playing:!!(state&256),back:!!this.back,goal:this.goal,values:this.values,keys:[...this.keys]});
    }
    return true;
  }
}
registerProcessor('shroom-set',PerformanceSet);
