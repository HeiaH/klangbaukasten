# SPDX-License-Identifier: MPL-2.0
"""Check the displayed notes as well as the sequencer data in the host scenarios."""
from pathlib import Path
import sys
from PIL import Image

root = Path(sys.argv[1])


def frame(case, name):
    return Image.open(root / ("shroom_" + case) / (name + ".png")).convert("RGB")


def bright(image, x, y):
    return min(image.getpixel((x, y))) > 180


for suffix, top, pitch in [("", 53, 8), ("-large", 50, 7)]:
    grid = frame("drumgrid", "drum-grid-all-eleven" + suffix)
    for row, col in enumerate([0, 4, 0, 6, 7, 9, 10, 11, 12, 13, 14]):
        y = top + row * pitch
        assert bright(grid, 57 + 11 * col, y), (suffix, row, col)
        assert not bright(grid, 57 + 11 * 15, y), (suffix, row)

poly = frame("drumgridpoly", "drum-grid-polyrhythm")
# The eighth sixteenth lands on the third cell of the five-step hat loop.
for y, col in [(62, 7), (90, 2)]:
    def green(x):
        r, g, b = poly.getpixel((57 + 11 * x, y))
        return g - b
    assert max(range(16), key=green) == col

roll = frame("pianoroll", "piano-roll")
assert [79 - row for row in range(27) if bright(roll, 40, 49 + 3 * row)] == [67, 64, 60]
# Throws uses physical key numbers, including a Key suppressed by another Only row.
def region(name, box, case="throws"):
    return frame(case, name).crop(box).tobytes()


for key in range(24):
    x, y = 30 + 17 * (key % 12), 50 + 21 * (key // 12)
    tile = (x, y, x + 16, y + 18)
    assert (region("idle", tile) != region("pair", tile)) == (key in (7, 18)), key
for before, after, box in [("count", "later", (155, 25, 235, 45)),
                           ("native", "suppressed", (5, 76, 235, 115)),
                           ("route", "late", (5, 50, 235, 93))]:
    assert region(before, box) != region(after, box), before
gate = (45, 119, 195, 139)
assert region("weave-on", gate, "matrix") != region("weave-off", gate, "matrix")

# Build crosses its second threshold, Move adds a third destination, reset clears both layouts.
def target_line(name):
    return region(name, (6, 118, 234, 138), "targets")


assert target_line("idle") == target_line("reset")
assert target_line("cancelled") == target_line("idle")
assert target_line("summed") == target_line("filter")
assert len({target_line(name) for name in ("idle", "filter", "both", "move")}) == 4
assert region("big", (4, 94, 80, 108), "targets") != region("clear", (4, 94, 80, 108), "targets")
assert region("native", (147, 25, 238, 45)) != region("suppressed", (147, 25, 238, 45))


# Physical knob caps. Sample away from text and the rounded corners.
for name, y in (("steps",158), ("empty",158), ("active",158), ("large",136), ("negative",136)):
    im = frame("caps", name)
    for i, expected in enumerate([(144,212,255), (115,240,162), (255,209,42), (255,109,40)]):
        cx = 30 + 60*i if y == 158 else 33 + 58*i
        color = im.getpixel((cx, y+1))
        assert all(abs(a-b) < 8 for a,b in zip(color, expected)), (name, i, color)
        left = cx - (29 if y == 158 else 28)
        mid = y + (27 if y == 158 else 42)
        for j in range(i+1):
            assert im.getpixel((left+2, mid-2*i+4*j)) == color, (name, i, j)
for i in range(4):
    box = (9+60*i, 175, 25+60*i, 194)
    assert region("empty", box, "caps") != region("settled", box, "caps"), i
# Negative depth fills the left half, leaving the right half empty.
neg = frame("caps", "negative")
assert neg.getpixel((135,201)) == neg.getpixel((149,137)) != neg.getpixel((166,201))
# Pad selection in the header follows the eleven black keys, including gaps.
slots = [frame("kit", f"slot{i}") for i in range(11)]
symbols = set()
for i, pos in enumerate((1,2,3,5,6,8,9,10,12,13,15)):
    x = 46 + 11*i + 2*(pos-i-1)
    for j, shot in enumerate(slots):
        assert (shot.getpixel((x, 24))[1] > 170) == (i == j), (i, j)
    symbols.add(slots[i].crop((x-4,26,x+5,33)).tobytes())
assert len(symbols) == 11
assert region("slot1", (40,24,170,36), "kit") == region("white", (40,24,170,36), "kit")
assert region("steps", (8,112,231,133), "kit") != region("pads", (8,112,231,133), "kit")
# Holding SEQ shows shortcuts. Releasing it restores the same two rows in PLAY.
play, hold, cancel = (frame("gridplay", n) for n in ("play", "hold", "cancel"))
for box in [(0,46,240,92), (0,96,240,142)]:
    assert play.crop(box) == cancel.crop(box)
    assert hold.crop(box) != play.crop(box)
write = frame("gridplay", "write")
assert play.getpixel((6,32))[2] > 150 and write.getpixel((6,32))[0] > 200
assert play.crop((8,28,20,37)) != write.crop((8,28,20,37))
for name, keys in [("down", {0,4,7}), ("pair", {0,7}), ("up", set())]:
    shot, idle = frame("gridplay", name), frame("gridplay", "idle")
    for key in range(27):
        xy = (24, 127 - 3*key)
        assert (shot.getpixel(xy) != idle.getpixel(xy)) == (key in keys), (name, key)

# The learned C major shape moves to D minor in diatonic mode.
down, up = frame("grip", "diat"), frame("grip", "clear")
for key in range(27):
    xy = (24, 127 - 3*key)
    assert (down.getpixel(xy) != up.getpixel(xy)) == (key in {9, 12, 16}), key

print("SHROOM views OK")
