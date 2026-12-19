"""Exercise the stand-alone harmony prototype in Chromium."""
from pathlib import Path
from playwright.sync_api import sync_playwright

with sync_playwright() as pw:
    browser = pw.chromium.launch(executable_path='/usr/bin/chromium', args=['--no-sandbox'])
    p = browser.new_page()
    errors = []
    p.on('pageerror', lambda e: errors.append(str(e)))
    p.route('http://localhost/harmony.html', lambda r: r.fulfill(path=Path('docs/harmony.html')))
    p.goto('http://localhost/harmony.html')
    p.set_default_timeout(5000)
    js = p.evaluate
    assert js('progression(state).map(c=>c.name)') == ['Cmaj7','Bm7♭5','E7♭9','Am9']
    assert js('pitch(chord(4,"b"),68)') == 'G♯4'
    assert js('progression({...state,path:"sub"})[2].name') == 'B♭7'
    assert js('progression({...state,path:"dominant",pickup:false})[0].name') == 'E7♭9'
    assert js('''()=>{let n=0
        styles.forEach((v,style)=>library[v].forEach((_,move)=>{
          for(let root=0;root<12;root++)for(let color=0;color<6;color++){
            for(const c of progression({...state,root,style,move,color,path:''})){
              last=voice(c)
              if(!last.every(m=>m>35&&m<100&&!pitch(c,m).includes('undefined')))throw Error(c.name)
            }
            n++
          }
        }))
        return n}''') >= 1296
    p.fill('#bpm','180')
    p.click('#listen')
    js('window.an=ctx.createAnalyser();out.connect(an)')
    p.wait_for_function('()=>{const x=new Float32Array(an.fftSize);an.getFloatTimeDomainData(x);return x.some(v=>Math.abs(v)>.001)}')
    p.click('#sub')
    assert js('pending!==null')
    p.wait_for_function('pending===null && index===0 && part===1')
    assert js('tick') == 5
    p.click('#stop')
    p.click('#add')
    p.click('#adopt')
    p.click('#add')
    p.click('#left')
    p.reload()
    assert js('chain.length===2 && chain[0].root===9')
    p.click('#run')
    assert js("queue.length===8 && kind==='CHAIN'")
    p.click('#stop')
    for w in [360,390,1360]:
        p.set_viewport_size({'width':w,'height':860})
        assert js('document.documentElement.scrollWidth<=innerWidth')
        assert p.locator('#keys button').count()==27
    assert not errors, errors
    browser.close()
    print('Harmony, audio output, bar cue, chain persistence and responsive keyboard passed')
