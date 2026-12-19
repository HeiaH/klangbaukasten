# SPDX-License-Identifier: MPL-2.0
"""Optional offline browser test. Run with the bundle directory and Playwright installed."""
import shutil
import sys
from pathlib import Path

from playwright.sync_api import sync_playwright


def check(browser, path):
    page = browser.new_page(viewport={"width": 1400, "height": 1000})
    errors = []
    page.on("pageerror", lambda exc: errors.append(str(exc)[:200]))
    page.context.set_offline(True)
    page.route("http://localhost/", lambda route: route.fulfill(path=path))
    page.goto("http://localhost/")
    if path.name.endswith("emulator.html"):
        faces = page.locator(".knobface").evaluate_all(
            "(els) => els.slice(-4).map(el => getComputedStyle(el).fill)")
        assert faces == ["rgb(144, 212, 255)", "rgb(115, 240, 162)",
                         "rgb(255, 209, 42)", "rgb(255, 109, 40)"], faces
        page.click("#go")
        page.wait_for_function('document.querySelector("#status").textContent.startsWith("On")')
        page.wait_for_timeout(800)
        marks = page.locator(".kit-mark").evaluate_all("""els => els.map(el => {
            const a = el.getBoundingClientRect(), b = el.parentNode.querySelector(".keyface").getBoundingClientRect();
            return [el.getAttribute("aria-label"), Math.abs(a.x+a.width/2-b.x-b.width/2), b.top-a.bottom];
        })""")
        assert len(marks) == 11 and len({m[0] for m in marks}) == 11, marks
        assert all(dx < 5 and gap > 0 for _, dx, gap in marks), marks
        for key in ["/", "/", "Space"]:
            page.keyboard.press(key, delay=46)
            page.wait_for_timeout(65)
        # Wait for the mode banner to expire. Transport must advance even
        # while the initial keyboard focus is on the MASTER slider.
        page.wait_for_timeout(1800)
        frames = set()
        for _ in range(5):
            frames.add(page.locator("#screen").screenshot())
            page.wait_for_timeout(175)
        assert len(frames) > 1, "Static screen after Space"
        page.keyboard.press("/", delay=55)
    else:
        page.wait_for_selector("#mbootopt:visible")
        assert page.locator("#go").is_enabled()
        assert "SHROOM Next" in page.inner_text("#status")
    assert not errors, errors
    print(path.name, page.inner_text("#status"), flush=True)
    page.close()


if __name__ == "__main__":
    with sync_playwright() as pw:
        browser = pw.chromium.launch(executable_path=shutil.which("chromium"))
        for name in ("shroom-installer", "shroom-card-installer", "shroom-emulator"):
            if name == "shroom-card-installer" and "--standard-only" in sys.argv[2:]:
                continue
            check(browser, Path(sys.argv[1]) / (name + ".html"))
        browser.close()
