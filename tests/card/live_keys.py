# SPDX-License-Identifier: MPL-2.0
"""Send ARP and a white key before a single tick. The card host offers --serve."""
from pathlib import Path
import subprocess
import tempfile

commands = ["run 380", "turn 1 2", "run 120", "expect trk 3", "expect gridplay 1", "expect dirty 0"]
for write in (False, True):
    if write:
        commands += ["buttons 512", "run 50", "buttons 0", "run 550", "expect gridplay 0"]
    for repeat in range(10):
        for degree, key in enumerate((0, 2, 4, 6, 7, 9, 11, 12), 1):
            commands += ["buttons 256", f"key {key} 110", "run 70", f"expect hlive {degree}",
                         "expect tkmiss 0", "expect hheard 1", "expect held3 0"]
            release = ["buttons 0", f"key {key} 0"]
            if repeat % 2:
                release.reverse()
            commands += [release[0], "run 25", release[1], "run 75", "expect hheard 0",
                         "expect keysheld 0", "expect dirty 0", "expect page Steps"]
with tempfile.TemporaryDirectory() as output:
    proc = subprocess.run(["app/build/host/loom-card_host", "--serve", output],
                          input="\n".join(commands + ["quit", ""]), text=True, stdout=subprocess.PIPE,
                          timeout=60, check=True)
Path("build/card/live-keys.txt").write_text(proc.stdout)
errors = [line for line in proc.stdout.splitlines() if "FAIL" in line]
if errors or proc.stdout.count("  ok ") != sum(line.startswith("expect ") for line in commands):
    raise SystemExit("Check build/card/live-keys.txt. " + " ".join(errors[:3]))
print("live-keys: 160 simultaneous ARP + key presses, both release orders, PLAY and WRITE ok")
