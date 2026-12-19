#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""SHROOM's version and package identity (docs/SHROOM-BUILDS.md).

  python3 tools/shroom_version.py               the next version (SHROOM_VERSION)
  python3 tools/shroom_version.py identity      its package identity (fm1.toml id_prefix + XXYYZZ, as fm1-base)
  python3 tools/shroom_version.py check         refuse a version that is not X.Y.Z, or whose identity is already
                                                in docs/SHROOM-BUILDS.md
  python3 tools/shroom_version.py record LOG [NOTE] [VARIANT]
                                                add the build in LOG (./build.sh --release output) to the table

fm1-base (base/tools/build.py) makes the identity from major, minor and patch only: a suffix (0.4.7b, -next) does
not change it, so two builds can look the same on the FM-1. Every build for the hardware gets its own X.Y.Z.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSION_FILE = ROOT / "SHROOM_VERSION"
TABLE = ROOT / "docs" / "SHROOM-BUILDS.md"
TOML = ROOT / "app" / "fm1.toml"
STRICT = re.compile(r"(\d{1,2})\.(\d{1,2})\.(\d{1,2})")


def version():
    return VERSION_FILE.read_text().strip()


def prefix(card=False):
    if card:
        return "FM-1_16"
    m = re.search(r'^id_prefix\s*=\s*"([^"]+)"', TOML.read_text(), re.M)
    if not m:
        raise SystemExit("Cannot read standard id_prefix")
    return m[1]


def identity(v, card=False):
    m = re.fullmatch(r"(\d{1,2})\.(\d{1,2})(?:\.(\d{1,2}))?(-[A-Za-z0-9]+)?", v)
    if not m:
        raise SystemExit(f"shroom_version: {v!r} is no X.Y[.Z][-suffix]")
    return prefix(card) + "%02d%02d%02d" % (int(m[1]), int(m[2]), int(m[3] or 0))


def rows():
    """[(version, identity)] of the table in docs/SHROOM-BUILDS.md"""
    out = []
    for line in TABLE.read_text().splitlines():
        cells = [c.strip() for c in line.strip().strip("|").split("|")]
        if len(cells) >= 2 and re.fullmatch(r"FM-1_\d+", cells[1]):
            out.append((cells[0], cells[1]))
    return out


def check():
    v = version()
    if not STRICT.fullmatch(v) or v != ".".join(str(int(x)) for x in v.split(".")):
        print(f"SHROOM_VERSION {v!r}: use X.Y.Z (digits only, a suffix does not change the identity)")
        return 1
    ident = identity(v)
    known = rows()
    taken = [r for r in known if r[1] in (ident, identity(v, True))]
    if taken:
        print(f"SHROOM_VERSION {v} has identity {ident}, already used by {', '.join(r[0] for r in taken)} "
              f"(docs/SHROOM-BUILDS.md): Build both variants before recording. Advance SHROOM_VERSION in the same commit as the register entries.")
        return 1
    if any(r[1].startswith((prefix(), prefix(True))) and r[1][-6:] >= ident[-6:] for r in known):
        print("SHROOM_VERSION must advance beyond registered builds")
        return 1
    print(f"SHROOM_VERSION {v}: identity {ident}, not used yet")
    return 0


def record(log, note="", variant="Standard"):
    text = Path(log).read_text(errors="replace")

    def one(pattern):
        found = re.findall(pattern, text, re.M)
        if len(found) != 1:
            raise SystemExit("Expected one complete clean release log with source commit")
        return found[0]

    pkg, v, ident = one(r"^package\s+(?:.*/)?(loom(?:-card)?)-([0-9.]+)\.fwsc\s+\d+ B, identity (FM-1_\d+)$")
    commit = one(r"^SHROOM source ([0-9a-f]{40})$")
    bid = one(r"^build\s+([0-9A-F]{8})\b")
    one(r"^SHROOM budget passed$")
    card = pkg == "loom-card"
    if variant != ("m-card" if card else "Standard"):
        raise SystemExit("Package variant mismatch")
    if v != version() or not STRICT.fullmatch(v) or ident != identity(v, card):
        raise SystemExit("Package version or identity mismatch")
    if any(old == ident for _, old in rows()):
        raise SystemExit("Package identity already registered")
    note = " ".join(note.replace("|", "/").split())
    row = f"| {v} | {ident} | {bid} | {commit} | {variant} | {note or '–'} |"
    with TABLE.open("a") as f:
        f.write(row + "\n")
    print(row)
    return 0


def main(argv):
    if len(argv) == 1:
        print(version())
        return 0
    if argv[1] == "identity":
        print(identity(version()))
        return 0
    if argv[1] == "check":
        return check()
    if argv[1] == "record" and len(argv) >= 3:
        return record(*argv[2:5])
    print(__doc__, file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv))
