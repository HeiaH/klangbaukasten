# SPDX-License-Identifier: MPL-2.0
"""Exercise the standalone performance page without a server or external requests."""
from pathlib import Path
from playwright.sync_api import sync_playwright, expect
import shutil

with sync_playwright() as pw:
    browser = pw.chromium.launch(executable_path=shutil.which("chromium"))
    page = browser.new_page(viewport={"width": 1280, "height": 850})
    errors = []
    page.on("pageerror", lambda e: errors.append(str(e)))
    page.context.set_offline(True)
    page.route("http://localhost/", lambda r: r.fulfill(path="build/perform/index.html"))
    page.goto("http://localhost/")
    page.click("#go")
    expect(page.locator("#hint")).to_contain_text("Live")
    page.locator("#m0").press("End")
    expect(page.locator("#v0")).to_have_text("100%")
    page.keyboard.down("t")
    expect(page.locator("#active")).to_have_text("Drum Build")
    page.select_option("#target", "2")
    page.click("#drop")
    expect(page.locator("#current")).to_have_text("03 Peak")
    expect(page.locator("#v0")).to_have_text("0%")
    expect(page.locator("#active")).not_to_contain_text("Drum Build")
    page.keyboard.up("t")
    page.keyboard.press("Space")
    expect(page.locator("#go")).to_have_text("Start")
    page.click("summary")
    page.click("#add")
    expect(page.locator(".route")).to_have_count(10)
    page.locator(".route").last.locator("select").first.select_option(index=5)
    page.click("#reset")
    expect(page.locator(".route")).to_have_count(9)
    for theme in ["Glut", "Lagune", "Spore"]:
        page.select_option("#theme", theme)
        expect(page.locator("html")).to_have_attribute("data-theme", theme)
    page.set_viewport_size({"width":390, "height":844})
    assert page.evaluate("document.documentElement.scrollWidth") <= 390
    assert not errors, errors
    browser.close()
