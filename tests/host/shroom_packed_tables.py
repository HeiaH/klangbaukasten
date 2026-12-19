#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Compare linked PI32v2 data. Pass matching 0.4.39 and 0.4.40 ELF files, before stripping."""
from pathlib import Path
import struct
import subprocess
import sys


class Image:
    def __init__(self, path):
        data = Path(path).read_bytes()
        assert data[:6] == b"\x7fELF\x01\x01", "expected little-endian ELF32"
        # Only the read-only app section holds these tables and their strings.
        headers = subprocess.check_output(["readelf", "-SW", path], text=True)
        line = next(line for line in headers.splitlines() if "] .text " in line)
        base, offset, size = (int(x, 16) for x in line.split("PROGBITS")[1].split()[:3])
        self.base = base
        self.text = data[offset:offset + size]
        self.symbols = {}
        for line in subprocess.check_output(["nm", "-S", path], text=True).splitlines():
            parts = line.split()
            if len(parts) == 4:
                self.symbols[parts[3]] = (int(parts[0], 16), int(parts[1], 16))

    def read(self, address, length):
        start = address - self.base
        assert 0 <= start <= len(self.text) - length
        return self.text[start:start + length]

    def table(self, name):
        return self.read(*self.symbols[name])

    def string(self, address):
        start = address - self.base
        assert 0 <= start < len(self.text)
        return self.text[start:self.text.index(b"\0", start)]

    def strings(self, name):
        return [self.string(ptr) for ptr, in struct.iter_unpack("<I", self.table(name))]


def compare(old, new):
    # Compare every entry, including unused actions, empty labels and both font sizes.
    labels = 0
    for name in ("PAGE_NAME", "COMP_NAME", "VEL_VAL", "RAMP_VAL", "PORTA_VAL", "BEND_VAL",
                 "TON_VAL", "draw_slot.ABOUT", "pic_drumline.PAD", "pic_drumline.PAD4"):
        expected = old.strings(name)
        assert new.table(name) == b"\0".join(expected) + b"\0", name
        labels += len(expected)
    glyphs = old.strings("COMP_GLYPH")
    assert new.table("COMP_GLYPH") == b"".join(s.ljust(2, b"\0") for s in glyphs)
    actions = old.strings("ACTION_NAME")
    rows = [b"\0".join(actions[i:i + 8]) for i in range(0, len(actions), 8)]
    for (ptr,), row in zip(struct.iter_unpack("<I", new.table("ACTION_ROWS")), rows, strict=True):
        assert new.read(ptr, len(row) + 1) == row + b"\0", row
    print(labels + len(glyphs) + len(actions), "UI labels match")

    styles = new.strings("hm_style")
    titles = new.table("hm_titles").split(b"\0")
    moves = list(struct.iter_unpack("<IIBBB12sx", old.table("hm_moves")))
    assert len(titles) == len(moves) + 2 and titles[-2:] == [b"", b""]
    for i, (g, minor, count, ptr) in enumerate(struct.iter_unpack("<BBBxI", new.table("hm_moves"))):
        style, title, *meta, chords = moves[i]
        assert [g, minor, count] == meta and new.read(ptr, count) == chords[:count], i
        assert styles[g] == old.string(style) and titles[i] == old.string(title), i
    assert len(new.table("hm_moves")) == 8 * len(moves)
    print(len(moves), "Harmony IDs, styles, titles and chord sequences match")

    presets = list(struct.iter_unpack("<IBBH", old.table("PRESETS")))
    raw = old.table("PRESET_DATA")
    packed = bytearray()
    for i, (name, engine, role, start) in enumerate(presets):
        end = presets[i + 1][3] if i + 1 < len(presets) else len(raw)
        assert struct.unpack_from("<BBH", new.table("PRESETS"), i * 4) == (engine, role, len(packed)), i
        packed.extend(old.string(name) + b"\0" + raw[start:end])
    assert len(new.table("PRESETS")) == len(presets) * 4
    assert packed == new.table("PRESET_DATA")
    for name in ("PRESET_BASE", "PRESET_TPL_AT", "PRESET_TPL_N", "PRESET_TPL_DIFF"):
        assert old.table(name) == new.table(name), name
    print(len(presets), "preset IDs, names, roles, engines, templates and sound records match")


if __name__ == "__main__":
    compare(Image(sys.argv[1]), Image(sys.argv[2]))
