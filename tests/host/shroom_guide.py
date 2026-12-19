"""Smoke-test the self-contained FM-1 tutorial in Chromium."""
from pathlib import Path
from playwright.sync_api import sync_playwright

with sync_playwright() as pw:
    browser = pw.chromium.launch(executable_path='/usr/bin/chromium', args=['--no-sandbox'])
    for width in [1360, 390]:
        p = browser.new_page(viewport={'width': width, 'height': 850})
        errors = []
        p.on('pageerror', lambda e: errors.append(str(e)))
        p.set_default_timeout(12000)
        url = 'http://localhost/wegweiser.html'
        p.route(url, lambda route: route.fulfill(path=Path('docs/wegweiser.html')))
        p.goto(url)
        assert '0.4.43' in p.inner_text('header')
        assert p.locator('#starts button').count() == 4
        for n, name in enumerate(('beat', 'bass', 'melody', 'harmony'), start=1):
            p.click(f'#starts button:nth-child({n})')
            assert p.url.endswith(f'#7-{n}-0')
            p.click('#tryNote')
            p.wait_for_function(f"document.getElementById('sound-{name}').currentTime>0")
        p.evaluate('jump(7,5,2)')
        assert p.locator('#board .litCurrent').inner_text() == 'B1'
        assert p.locator('#board .invite').all_text_contents() == ['B2', 'B3']
        p.click('#resume')
        assert p.locator('#knobs .hit').inner_text() == 'K1'
        p.click('#next')
        assert p.locator('#tree .glyph').first.bounding_box()['width'] < 32
        assert p.locator('#knobs .dots em').count() == 10
        assert p.locator('#board .glyph').count() == 11
        assert p.locator('#side span').all_text_contents() == ['MASTER', 'SELECT', 'PRESETS', 'ALGORITHM']
        knobs = [e.bounding_box() for e in p.locator('#side i').all()]
        assert knobs[0]['x'] == knobs[2]['x'] < knobs[1]['x'] == knobs[3]['x']
        assert knobs[0]['y'] == knobs[1]['y'] < knobs[2]['y'] == knobs[3]['y']
        p.click('#starts button:nth-child(4)')
        assert p.is_visible('#fork #tryNote')
        p.click('#return')
        p.wait_for_selector('#socket #device')
        p.click('#related button')
        assert p.locator('#fork #side i').count() == 4
        p.click('#forward')
        p.click('#further button')
        p.click('#earlier')
        p.click('#return')
        p.wait_for_selector('#socket #device')
        assert p.url.endswith('#6-0-1')
        p.click('#groups button:nth-child(4)')
        p.click('#goals button:nth-child(2)')
        assert p.is_visible('#fork') and 'mehrfach' in p.inner_text('#subject')
        p.click('#screen')
        p.click('#close')
        p.keyboard.press('Escape')
        p.wait_for_selector('#socket #device')
        assert p.url.endswith('#6-0-1')
        p.reload()
        assert p.inner_text('#count').startswith('1 /')
        p.click('#listen button:nth-child(4)')
        p.wait_for_function('song.currentTime>=24 && !song.paused')
        p.evaluate('song.pause()')
        assert p.evaluate('document.documentElement.scrollWidth <= innerWidth')
        p.evaluate("jump(3,4,0)")
        assert p.is_visible('#cadence')
        p.evaluate("document.getElementById('changes').play()")
        p.wait_for_function("document.getElementById('changes').currentTime > 0.1")
        p.click('#related button')
        assert p.is_visible('#fork #cadence') and 'A-Moll' in p.inner_text('#subject')
        p.click('#return')
        p.wait_for_selector('#socket #device')
        p.evaluate("jump(3,0,0)")
        assert not p.is_visible('#cadence') and p.evaluate("document.getElementById('changes').paused")
        p.evaluate("jump(3,7,0)")
        assert p.is_visible('#bandDemo') and not p.is_visible('#cadence')
        p.evaluate("document.getElementById('bandSound').play()")
        p.wait_for_function("document.getElementById('bandSound').currentTime > 0.1")
        p.click('#related button')
        assert p.is_visible('#fork #bandDemo') and 'Scenes' in p.inner_text('#subject')
        p.click('#return')
        p.wait_for_selector('#socket #device')
        p.evaluate('jump(6,2,0)')
        p.click('#related button')
        assert p.is_visible('#fork #builderDemo')
        p.click('#builderChoices button:nth-child(2)')
        p.wait_for_function('builderSound.currentTime>=2 && !builderSound.paused')
        p.click('#forward')
        p.click('#forward')
        assert p.locator('#board .hold').inner_text() == 'W2'
        assert p.locator('#board .hit:not(.hold)').inner_text() == 'W9'
        assert p.locator('#controls .pending').inner_text() == 'SAVE'
        p.click('#return')
        p.wait_for_selector('#socket #device')
        assert p.url.endswith('#6-2-0') and p.evaluate('builderSound.paused')
        p.evaluate('jump(8,0,2)')
        assert p.is_visible('#builderDemo')
        assert p.evaluate('document.documentElement.scrollWidth <= innerWidth')
        p.evaluate('jump(9,0,0)')
        assert p.locator('#board .bl.hit .glyph').count() == 1
        print(width, p.evaluate("""()=>{let n=0
        data.forEach((g,a)=>g[2].forEach((w,b)=>w.slice(2).forEach((s,i)=>{
          jump(a,b,i)
          if(!shots[s[0]] || !$('related').children.length)throw Error(s[0])
          n++
        })))
        return n}"""))
        p.goto(p.url.split('#')[0]+'#6-0-0')
        p.wait_for_function("document.getElementById('heading').textContent==='Beat'")
        p.evaluate("()=>{for(let i=0;i<total;i++)$('next').click()}")
        assert p.evaluate("done.size===total")
        assert not errors, errors[:2]
        p.close()
    browser.close()
