"""Check every generated glyph against its source face, including tall ink boxes."""
import re
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import gen_font

with tempfile.TemporaryDirectory() as tmp:
    header = Path(tmp) / "loom_font.h"
    gen_font.main(header)
    text = header.read_text()


count = 0
for spec in gen_font.SIZES:
    prefix = "LFONT_" + spec[0]
    if spec[0] == "M":
        assert "LFONT_M_DATA" not in text
        assert "LFONT_M = {" in text
        continue
    adv, boxes, offsets, data = gen_font.face(*spec)[6:]
    if spec[0] == gen_font.REGION:
        region = gen_font.in_region()
        assert region[:len(data)] == bytes(data)
        tail = region[len(data):]
        n = len(adv)
        assert len(tail) == 5*n
        assert tail[:n] == bytes(adv)
        for i in range(n):
            pos = n + 4*i
            word = int.from_bytes(tail[pos:pos+4], "little")
            assert word >> 18 == offsets[i]
            assert (word & 7, word >> 3 & 31, word >> 8 & 31, word >> 13 & 31) == tuple(boxes[i])
    else:
        match = re.search(rf"uint32_t {prefix}_METRICS\[\d+\] = (.*?);", text)
        assert match, prefix
        metrics = list(map(int, re.findall(r"\d+", match[1])))
        assert len(metrics) == len(adv)
        for i, word in enumerate(metrics):
            assert word >> 20 == offsets[i]
            assert word >> 16 & 15 == adv[i]
            assert (word & 7, word >> 3 & 15, word >> 7 & 15, word >> 11 & 31) == tuple(boxes[i])
    count += len(adv)
print(count, "glyph metrics, offsets and scaled M OK")
