# SPDX-License-Identifier: MPL-2.0
"""Check actual USB MIDI events, including the repeated pitch after key-up."""
from pathlib import Path
import sys


def check(path, expected):
    active = set()
    starts = []
    for line in path.read_text().splitlines():
        if not line.endswith("-> USB"):
            continue
        time, _, status, note, velocity, *_ = line.split()
        if status not in ("91", "81"):
            continue
        if status == "91" and int(velocity, 16):
            assert note not in active, (path, "overlap", line)
            active.add(note)
            starts.append((int(time), note))
        else:
            # A live release can cancel an attack still in the look-ahead.
            active.discard(note)
    assert not active, (path, "stuck", active)
    assert len(starts) == expected, (path, starts)
    return starts


root = Path(sys.argv[1])
check(root / "shroom_arp_stuck/midi_out.txt", 39)
hits = check(root / "shroom_midi_retrigger/midi_out.txt", 10)
assert all(n == "35" for _, n in hits), hits
assert all(110 <= b[0]-a[0] <= 140 for a,b in zip(hits, hits[1:])), hits
print("ARP releases and ten consecutive F3 attacks on USB channel 2 OK")
