# SPDX-License-Identifier: MPL-2.0
"""Check both offline installers against the build products before publishing."""
import base64
import hashlib
import json
from pathlib import Path
import re
import sys
import zlib


def decode(url):
    return base64.b64decode(url.split(",", 1)[1], validate=True)


def check_bundle(site, out, version, standard_only=False):
    for stem, app in (("shroom", "loom"), ("shroom-card", "loom-card")):
        if standard_only and app == "loom-card":
            continue
        html = (out / f"{stem}-installer.html").read_text()
        meta = json.loads(re.search(r"^const meta = (.+);$", html, re.M)[1])
        card = app == "loom-card"
        assert meta["version"] == version + (" (card)" if card else "")
        numbers = version.split("-")[0].split(".")
        assert 2 <= len(numbers) <= 3
        digits = "".join(f"{int(n):02d}" for n in numbers).ljust(6, "0")
        assert meta["product"] == ("FM-1_16" if card else "FM-1_10") + digits
        package = (out / f"{stem}-next.fwsc").read_bytes()
        assert decode(meta["pkg"]) == package == Path(f"app/build/{app}-{version}.fwsc").read_bytes()
        assert hashlib.sha256(decode(meta["boot"]["pkg"])).hexdigest() == meta["boot"]["sha256"]
        assert decode(meta["res"]) == Path(f"app/build/{app}-{version}-res.bin").read_bytes()
        if app == "loom-card":
            files = json.loads(re.search(r"^const FACTORY_FILES = (.+);$", html, re.M)[1])
            folder = site / "firmware/factory"
            index = decode(files["index.json"])
            assert index == (folder / "index.json").read_bytes()
            for item in json.loads(index):
                data = decode(files[item["name"]])
                assert len(data) == item["size"] and zlib.crc32(data) == item["crc"]
        else:
            assert base64.b64encode((site / "samples/factory.bin").read_bytes()).decode() in html
        print(stem, "package, resources, bootloader and factory sounds OK")
    wasm = Path("app/build/emu/app.wasm").read_bytes()
    assert wasm.startswith(b"\0asm") and base64.b64encode(wasm).decode() in (out / "shroom-emulator.html").read_text()
    print("Embedded emulator OK")


if __name__ == "__main__":
    check_bundle(Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], "--standard-only" in sys.argv[4:])
