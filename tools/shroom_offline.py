# SPDX-License-Identifier: MPL-2.0
"""Bundle the standard make_pages installer and the --web emulator for file://."""
import base64
import json
from pathlib import Path
import re
import shutil
import sys


def uri(data, mime="application/octet-stream"):
    return f"data:{mime};base64," + base64.b64encode(data).decode("ascii")


def module(path):
    # The generated app and worklet entry points use relative static imports.
    js = path.read_text().replace("loom-emu-", "shroom-next-emu-")
    js = js.replace("xy-emu-store", "shroom-next-legacy-store")
    js = re.sub(r'^(import .*?)"(\./[^"]+\.js)"',
                lambda m: m[1] + '"' + module(path.parent / m[2]) + '"', js, flags=re.M)
    return uri(js.encode(), "text/javascript")


def installer(site, out, card=False):
    root = site / "install" / ("card" if card else "")
    stem = "shroom-card" if card else "shroom"
    variant = "m-card" if card else "Standard"
    html = (root / "index.html").read_text()
    html = re.sub(r'<header class="lm-top">.*?</header>', '', html, flags=re.S)
    meta = json.loads(re.search(r'^const meta = (.+);$', html, re.M)[1])
    shutil.copyfile(root / meta["pkg"], out / (stem + "-next.fwsc"))
    paths = [meta["pkg"], meta["res"], meta["boot"]["pkg"]]
    if card:
        folder = site / "firmware/factory"
        files = {f.name: uri(f.read_bytes()) for f in folder.iterdir() if f.is_file()}
        for entry in json.loads((folder / "index.json").read_text()):
            if entry["name"] not in files:
                raise ValueError(entry["name"])
        html = html.replace('const FACTORY_URL = "../../firmware/factory/";',
                            "const FACTORY_FILES = " + json.dumps(files, sort_keys=True) + ";")
        html = html.replace('FACTORY_URL + "index.json"', 'FACTORY_FILES["index.json"]')
        html = html.replace("FACTORY_URL + encodeURIComponent(f.name)", "FACTORY_FILES[f.name]")
        if "FACTORY_URL" in html or html.count("fetch(FACTORY_FILES[") != 2:
            raise ValueError("Unexpected card factory loader")
    else:
        paths.append("../samples/factory.bin")
        html = html.replace('href="card/"', 'href="shroom-card-installer.html"')
    for path in paths:
        if html.count('"' + path + '"') != 1:
            raise ValueError(path)
        html = html.replace('"' + path + '"', json.dumps(uri((root / path).read_bytes())))
    html = html.replace('"backup": true', '"backup": false')
    repo = "https://github.com/HeiaH/HeiaH-Shroom/tree/shroom-next"
    html = html.replace('href="../../"' if card else 'href="../"', f'href="{repo}"')
    html = html.replace("https://github.com/charlesvestal/fm1-loom", repo)
    html = html.replace("Install · LOOM-8", f"Install · SHROOM Next {variant}")
    html = html.replace("LOOM-8 ${meta.version}", "SHROOM Next ${meta.version} (LOOM-8)")
    html = html.replace("${meta.res} did not load", "Resources did not load")
    html = html.replace("Install LOOM-8", f"Install SHROOM Next {meta['version']}")
    html = html.replace("</h1>", f"</h1><p>FM-1 · {variant} · LOOM-8 fork · Preview. Back up your projects before installing.</p>")
    html += "\n<!--\n" + (site / "firmware/m-bootloader-LICENSE.txt").read_text() + "\n-->\n"
    (out / (stem + "-installer.html")).write_text(html)


def bundle(site, out):
    out.mkdir(parents=True, exist_ok=True)
    installer(site, out)
    if (site / "harmony.html").exists():
        shutil.copyfile(site / "harmony.html", out / "harmony.html")
    if (site / "wegweiser.html").exists():
        shutil.copyfile(site / "wegweiser.html", out / "wegweiser.html")
    if (site / "install/card/index.html").exists():
        installer(site, out, card=True)
    emu = Path("app/build/emu")
    page = (emu / "index.html").read_text().replace("loom-emu-", "shroom-next-emu-")
    page = page.replace('<link rel="stylesheet" href="../fonts/fonts.css">', '')
    page = page.replace("<h1>LOOM-8</h1>", "<h1>SHROOM Next</h1>")
    for name in ("./app.js", "app_worklet.js", "worklet.js", "app.wasm"):
        if page.count('"' + name + '"') != 1:
            raise ValueError(name)
        url = module(emu / name) if name.endswith(".js") else uri((emu / name).read_bytes(), "application/wasm")
        page = page.replace('"' + name + '"', json.dumps(url))
    if not (emu / "reader/words.js").exists():
        page = page.replace('import("./reader/words.js")', 'Promise.resolve(null)')
        page = page.replace('name="speak" value="voice"', 'name="speak" value="voice" disabled')
    (out / "shroom-emulator.html").write_text(page)


if __name__ == "__main__":
    bundle(Path(sys.argv[1]), Path(sys.argv[2]))
