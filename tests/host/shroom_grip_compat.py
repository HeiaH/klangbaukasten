# SPDX-License-Identifier: MPL-2.0
"""0.4.43 golden store and PCM. Regenerate only with that host, using
shroom_grip_legacy.xy then shroom_grip_compare.xy with LOOM_LOAD=20.
The second save changes the save counter, so compare to the old *second* save.
"""
import base64
import gzip
import hashlib
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

here = Path(__file__).resolve().parent
host = Path(sys.argv[1]).resolve()
golden = {
    "scene.wav": "a82aa78e76fa4dd78422d80f9371ace86cd1ac2ed3c086d8fc568114999052b2",
    "chain.wav": "5f7e1a8619d0817e6e9aaff27595c32c5ba00eeaa2ae0183faee02971c209b84",
    "players.wav": "ac4d1606be78266d7ec6a00b62db4a182aa0d956e7a3e8bea54fd42e414b53bc",
    "resaved.bin": "3f8278bace4dabbc13f415e9215955d9867f98cb5078a5cce789a86b3ad1d203",
}


def run(script):
    (root / "test.xy").write_text(script)
    subprocess.run([host, "test.xy", "."], cwd=root, check=True,
                   env=dict(os.environ, LOOM_LOAD="20"))


with tempfile.TemporaryDirectory() as work:
    root = Path(work)
    data = gzip.decompress(base64.b64decode((here / "shroom_grip_043.gz.b64").read_bytes()))
    (root / "old43.bin").write_bytes(data)
    run((here / "shroom_grip_compare.xy").read_text())
    for name, digest in golden.items():
        raw = (root / name).read_bytes()
        assert hashlib.sha256(raw).hexdigest() == digest, name
        if name.endswith(".bin"):
            assert b"HG01" not in raw
        else:
            assert any(raw[44:]), name

    run("""wait 380
storeload old43.bin
projload 1
wait 400
track 3
press SEQ
tap ARP
release SEQ
tapkey 7
tapkey 11
tapkey 14
turn K1 1
expect grip 1
projsave 1 Scene
storesave new.bin
""")
    data = (root / "new.bin").read_bytes()
    marker = data.index(b"HG01")
    offset = 0
    while True:
        size, = struct.unpack_from("<i", data, offset)
        end = offset + 4 + max(0, size)
        if end > marker:
            break
        offset = end
    assert end - marker == 96
    assert data[marker+4:marker+8] == bytes([1, 88, 0, 0])
    check = """wait 380
storeload check.bin
projload 1
wait 400
track 3
expect grip {}
expect note 3 1 1 62
expect hbtrack 2
press HOME
tapkey w1
release HOME
expect hdraft 338
"""
    # Corrupt T8 after a valid T3. The whole extension must be discarded.
    for index, value in [(None, None), (4, 2), (5, 87), (8, 0), (93, 9), (94, 6),
                         (95, 1), (30, 0), (31, 60), (40, 2)]:
        copy = bytearray(data)
        if index is not None:
            copy[marker+index] = value
        (root / "check.bin").write_bytes(copy)
        run(check.format(int(index is None)))
    for cut in (1, 88, 94):
        copy = bytearray(data[:end-cut] + data[end:])
        struct.pack_into("<i", copy, offset, size-cut)
        (root / "check.bin").write_bytes(copy)
        run(check.format(0))
