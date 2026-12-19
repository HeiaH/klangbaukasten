#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Check linked 0.4.41 and 0.4.42 ELF files, then their resource images."""
import struct
import sys
from pathlib import Path
from shroom_packed_tables import Image


def compare(old, new, res0, res1):
    assert Path(res0).read_bytes() == Path(res1).read_bytes(), "resource image changed"
    for name in ("GKIT_DATA", "GKIT_AT", "PRESETS", "PRESET_DATA", "hm_titles"):
        assert old.table(name) == new.table(name), name
    rows = list(struct.iter_unpack("<BBBxI", old.table("hm_moves")))
    packed = list(struct.iter_unpack("<BBBB", new.table("hm_moves")))
    assert len(rows) == len(packed) == 35
    chords = new.table("hm_data")
    for i, ((group, minor, count, ptr), (g, m, n, offset)) in enumerate(zip(rows, packed)):
        assert (group, minor, count) == (g, m, n), i
        assert old.read(ptr, count) == chords[offset:offset+n], i
    print("All 35 progressions, preset data, kits and resources match")


if __name__ == "__main__":
    compare(Image(sys.argv[1]), Image(sys.argv[2]), *sys.argv[3:])
