"""Run with python3 tests/ux/harmony/check_builder.py (Playwright + Chromium)."""
from pathlib import Path
from shutil import which

from playwright.sync_api import sync_playwright

HTML = Path(__file__).resolve().parents[3] / "docs/ux/SHROOM-Harmony-Build.html"


def check(page):
    # At 120 BPM one beat is 500 ms. Advance the transport deterministically.
    page.clock.install()
    page.clock.pause_at(page.evaluate("Date.now() + 1000"))
    page.set_content(HTML.read_text(encoding="utf-8"))
    page.select_option("#tempo", "120")
    go = page.clock.run_for
    js = page.evaluate

    def button(name):
        page.locator("#" + name).dispatch_event("click")

    def tap(key):
        page.keyboard.press(key)

    def put(degree, position):
        page.keyboard.down(degree)
        tap(position)
        page.keyboard.up(degree)

    def undo():
        button("home")
        button("undo")

    def notice():
        msg = page.locator("#toast").inner_text()
        assert "DRAFT REPLACED" in msg and "HOME + REC" in msg, msg

    put("2", "a")
    put("5", "s")
    button("play")
    go(750)
    assert js("rolling && step===0 && displayBeat===1")
    put("6", "a")
    assert js("slots[0].d===5")
    js("window.beforeUndo = {clock, backing, nextTime}")
    undo()
    assert js("rolling && slots[0].d===1 && displayBeat===1")
    assert js("clock===beforeUndo.clock && backing===beforeUndo.backing && nextTime===beforeUndo.nextTime")
    go(1249)
    assert js("displayBeat===3 && step===0")
    go(1)
    assert js("step===1 && displayBeat===0 && shown.d===4")
    go(2000)
    assert js("step===0 && shown.d===1")
    button("play")

    button("edit")
    assert js("buttons[12].children[1].textContent==='Play'")
    assert js("buttons[14].children[1].textContent==='Stop'")
    tap("a")  # W9 saves Dm G in phrase 1.
    button("edit")
    put("6", "a")
    button("edit")
    tap("a")  # Phrase 2 is Am G.
    tap("1")
    notice()
    assert js("slots[0].d===1 && !rolling")
    undo()
    assert js("slots[0].d===5 && !rolling")
    tap("g")  # W13
    assert js("rolling && !all")
    go(250)
    tap("2")
    tap("1")
    assert js("queue===0 && slots[0].d===5")
    assert page.locator(".key.queued").count() == 1
    assert page.locator(".slot.queued").count() == 1
    assert js("buttons[0].classList.contains('queued')")
    lamp = "getComputedStyle(buttons[0].firstElementChild).boxShadow"
    for _ in range(3):
        assert js(lamp) == "none"
        go(250)
        assert js(lamp) != "none"
        go(250)
    go(249)
    assert js("queue===0 && slots[0].d===5")
    go(1)
    notice()
    assert js("queue===-1 && slots[0].d===1 && rolling && step===0")
    assert not page.locator(".queued").count()
    undo()
    assert js("slots[0].d===5 && rolling")
    go(2000)
    assert js("step===1 && rolling")
    tap("2")
    undo()  # Removes the second phrase while it is cued.
    assert js("queue===-1 && rolling && chain.length===1")
    go(2000)
    assert js("rolling && step===0")
    tap("h")  # W14
    assert js("all && rolling")
    undo()
    assert js("all && rolling && part===0")
    tap("j")  # W15
    assert js("!rolling && queue===-1")
    button("clear")
    put("1", "a")
    button("play")
    undo()  # Even an empty draft must preserve the bar clock.
    go(2000)
    assert js("rolling && step===-1"), js("({rolling,step,slots,editing,hint,beat})")
    put("3", "a")
    go(2000)
    assert js("rolling && step===0 && shown.d===2")


if __name__ == "__main__":
    with sync_playwright() as pw:
        browser = pw.chromium.launch(executable_path=which("chromium"))
        page = browser.new_page()
        errors = []
        page.on("pageerror", lambda error: errors.append(str(error)))
        check(page)
        assert not errors, errors
        browser.close()
        print("Harmony Build regression checks passed")
