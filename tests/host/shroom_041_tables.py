#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Check linked 0.4.40 vs 0.4.41 ELF and corresponding resource images."""
import struct
import sys
from pathlib import Path
from shroom_packed_tables import Image


def sections(path):
    raw = Path(path).read_bytes()
    base = raw.index(b"LRS1")
    n, = struct.unpack_from("<H", raw, base+4)
    for i in range(n):
        tag, offset, length = struct.unpack_from("<4sII", raw, base+8+12*i)
        yield tag, raw[base+offset:base+offset+length]


def compare(old, new, res0, res1):
    assert set(res0) == set(res1)
    for tag in res0.keys() - {b"LFL1"}:
        assert res0[tag] == res1[tag], tag
    for name in ("PRESET_DATA", "PRESET_BASE", "PRESET_TPL_AT", "PRESET_TPL_N", "PRESET_TPL_DIFF"):
        assert old.table(name) == new.table(name), name
    presets = list(struct.iter_unpack("<BBH", old.table("PRESETS")))
    assert len(presets) == 176
    assert b"".join(struct.pack("<BH", e | r << 4, off) for e, r, off in presets) == new.table("PRESETS")
    for face in ("XS", "S", "B", "L"):
        base = f"LFONT_{face}_"
        advances, boxes, offsets = [old.table(base+name) for name in ("ADV", "BOX", "OFF")]
        if face == "L":
            data = res1[b"LFL1"]
            payload = bytearray(advances)
            for i, (offset,) in enumerate(struct.iter_unpack("<H", offsets)):
                x, y, w, h = boxes[4*i:4*i+4]
                payload.extend(struct.pack("<I", x | y<<3 | w<<8 | h<<13 | offset<<18))
            split = len(data) - len(payload)
            assert any(data[:i] == res0[b"LFL1"][:i] and data[i:i+len(payload)] == payload
                       for i in range(split-3, split+1))
        else:
            assert old.table(base+"DATA") == new.table(base+"DATA")
            metrics = new.table(base+"METRICS")
            assert len(metrics) == 4*len(advances)
            for i, (word,) in enumerate(struct.iter_unpack("<I", metrics)):
                assert word >> 20 == struct.unpack_from("<H", offsets, i*2)[0]
                assert word >> 16 & 15 == advances[i]
                assert bytes([word & 7, word >> 3 & 15, word >> 7 & 15, word >> 11 & 31]) == boxes[4*i:4*i+4]
    print("All 176 preset IDs, sound data, font bitmaps and metrics, and non-font resources match")


if __name__ == "__main__":
    compare(Image(sys.argv[1]), Image(sys.argv[2]), dict(sections(sys.argv[3])), dict(sections(sys.argv[4])))
