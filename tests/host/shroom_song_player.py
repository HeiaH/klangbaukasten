# SPDX-License-Identifier: MPL-2.0
"""Optional Chromium test of the bar player with local copies of the Pages files."""
from pathlib import Path
import shutil
import sys
from urllib.parse import urlparse

from playwright.sync_api import sync_playwright


def exercise(page, folder):
    errors = []
    page.on("pageerror", lambda error: errors.append(str(error)))
    page.set_default_timeout(7000)

    def serve(route):
        name = Path(urlparse(route.request.url).path).name
        if name in {"index.html", "92.mp3", "120.mp3", "148.mp3"}:
            route.fulfill(path=folder / name)
        else:
            route.abort()

    page.route("**/*", serve)
    page.goto("https://example.test/20-takte/index.html")
    assert page.locator(".bar").count() == 20
    page.get_by_role("button", name="Takt 8 · Cmaj7", exact=True).click()
    page.wait_for_function("source && $('where').textContent==='Takt 8'")
    page.locator("#play").click()
    paused = page.evaluate("position()")
    assert 7 <= paused < 8
    for speed in [92, 148, 120]:
        paused = page.evaluate("position()")
        page.locator("#tempo button", has_text=str(speed)).click()
        assert page.evaluate("position()") == paused
        page.locator("#play").click()
        page.wait_for_function("s=>bpm===s && source && source.buffer.duration>=width()*20", arg=speed)
        page.locator("#play").click()
    page.locator("#cross").click()
    page.wait_for_function("source && source.loop && lo===7 && hi===9 && position()>=7 && position()<8")
    page.wait_for_function("$('where').textContent==='Takt 9' && $('chord').textContent==='Dm7'")
    assert page.locator(".bar.now .lit").count() == 4
    page.wait_for_function("$('where').textContent==='Takt 8'")
    assert page.locator(".bar.now .lit").count() == 3
    page.locator("#stop").click()
    page.get_by_role("button", name="Climax Takt 17–20").click()
    page.locator("#repeat").click()
    page.wait_for_function("source && source.loop && lo===16 && hi===20")
    page.locator("#pass").click()
    page.wait_for_function("source && !source.loop && position()>=16")
    page.locator("#stop").click()
    for width in [390, 800, 860, 1200]:
        page.set_viewport_size(dict(width=width, height=810))
        assert page.evaluate("document.documentElement.scrollWidth===innerWidth"), width
    assert page.locator("#error").is_hidden()
    assert not errors, errors


if __name__ == "__main__":
    folder = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parents[2] / "docs/20-takte"
    with sync_playwright() as pw:
        browser = pw.chromium.launch(executable_path=shutil.which("chromium"))
        exercise(browser.new_page(), folder)
        browser.close()
    print("20 bars, tempo changes, transport, 8/9 and section loops, layout OK")
