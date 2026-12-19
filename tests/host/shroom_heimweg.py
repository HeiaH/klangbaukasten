# SPDX-License-Identifier: MPL-2.0
"""Optional Chromium smoke test of the offline 0.5 interaction study (needs Playwright)."""
from pathlib import Path
import shutil

from playwright.sync_api import sync_playwright


def exercise(page):
    errors = []
    page.on("pageerror", lambda error: errors.append(str(error)))
    page.set_content((Path(__file__).resolve().parents[2] / "docs/heimweg.html").read_text())
    page.set_default_timeout(3000)

    def hit(key):
        page.locator("#" + key).click()

    def check(view, step, ear=False, voices=0):
        observed = page.evaluate("[pages[page],stage,ear,voices.size,pinned]")
        assert observed == [view, step, ear, voices, False], observed
        assert not errors, errors

    def jump(key, latch):
        if latch:
            page.locator("#HOME").click(delay=730)
            assert page.evaluate("pinned")
            hit(key)
        else:
            page.keyboard.down("Space")
            hit(key)
            page.keyboard.up("Space")

    for latch in [False, True]:
        hit("gripB" if latch else "gripA")
        hit("W5")
        hit("K1")
        check("Filter", 1)
        jump("W2", latch)
        check("Harmony", 2)
        jump("W16", latch)
        check("Harmony", 3, True)
        hit("PLAY")
        hit("W5")
        hit("K2")
        check("Harmony", 5, True)
        page.keyboard.down("a")
        jump("W3", latch)
        check("Band", 6, True, 1)
        hit("K1")
        page.keyboard.up("a")
        check("Band", 7, True)
        jump("W1", latch)
        jump("W1", latch)
        check("Filter", 9, True)
        assert page.evaluate("cut===75 && bass && move===1 && !!loop")
        hit("PLAY")
        check("Filter", 9)

    hit("restart")
    page.locator("#HOME").click(delay=730)
    hit("HOME")
    check("Filter", 0)
    # A pinned map cannot alter the sound. PLAY remains an immediate transport control.
    page.locator("#HOME").click(delay=730)
    hit("K1")
    assert page.evaluate("cut===60 && !pinned")
    page.locator("#HOME").click(delay=730)
    hit("PLAY")
    assert page.evaluate("!!loop && !pinned")
    hit("PLAY")
    page.keyboard.down("Space")
    page.wait_for_timeout(700)
    hit("K1")
    page.keyboard.up("Space")
    check("Filter", 0)
    page.locator("#HOME").drag_to(page.locator("#W2"))
    check("Harmony", 0)
    assert page.evaluate("task()[0]") == "W1"
    jump("W1", False)
    check("Filter", 0)
    hit("blind")
    for width in [390, 1024, 1440]:
        page.set_viewport_size(dict(width=width, height=800))
        assert page.evaluate("document.documentElement.scrollWidth===innerWidth")
    hit("find")
    hit("restart")
    page.locator("#HOME").click(delay=730)
    page.keyboard.press("ArrowRight")
    assert page.evaluate("goal==='FX' && pinned && page===0 && cut===60 && !loop")
    page.keyboard.press("ArrowLeft")
    assert page.evaluate("goal==='W16' && pinned && !ear")
    hit("HOME")
    # Only the chosen button pulses. The second gesture must return to Filter.
    for key in ["ARP", "SEQ", "ENV", "EDIT", "LFO", "FX", "SEL", "GLO", "W2", "W3"]:
        hit("goal-" + key)
        assert page.locator(".panel .target").get_attribute("id") == "HOME"
        page.keyboard.down("Space")
        assert page.locator(".panel .target").get_attribute("id") == key
        hit(key)
        page.keyboard.up("Space")
        assert page.evaluate("key=>pageKeys[page]===key && !goal && path.length===1", key)
        hit("goal-W1")
        jump("W1", False)
        check("Filter", 0)
    hit("goal-W16")
    jump("W16", True)
    check("Filter", 0, True)
    assert page.evaluate("document.documentElement.scrollWidth===innerWidth")
    assert not errors, errors


if __name__ == "__main__":
    with sync_playwright() as pw:
        browser = pw.chromium.launch(executable_path=shutil.which("chromium"))
        try:
            exercise(browser.new_page())
        finally:
            browser.close()
    print("Both routes, held note, return, cancel, detour and viewport checks OK")
