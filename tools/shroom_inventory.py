#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Export sections and all sized ELF functions/objects, including aliases, to CSV.

python3 tools/shroom_inventory.py app/build/loom.elf > build/standard.csv
The flash package is compressed in part. Do not sum symbol sizes as a slot estimate.
"""
import csv
import os
from pathlib import Path
import re
import subprocess
import sys


def inventory(path):
    def read(flag):
        return subprocess.check_output(["readelf", "-W", flag, str(path)],
                                       text=True, env=dict(os.environ, LC_ALL="C"))

    sections = {}
    for line in read("-S").splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\.\S+)\s+\S+\s+(\w+)\s+\w+\s+(\w+)", line)
        if m:
            sections[m[1]] = m[2], int(m[3], 16), int(m[4], 16)
    if ".text" not in {s[0] for s in sections.values()}:
        raise ValueError(f"{path}: missing .text")
    rows = []
    for line in read("-s").splitlines():
        fields = line.split(maxsplit=7)
        if len(fields) != 8 or fields[6] not in sections or fields[3] not in ("FUNC", "OBJECT"):
            continue
        _, addr, size, kind, _, _, idx, name = fields
        if int(size, 0):
            rows.append((sections[idx][0], kind, int(size, 0), addr, name))
    if not rows:
        raise ValueError(f"{path}: missing symbols")
    for section, addr, size in sections.values():
        rows.append((section, "SECTION", size, f"{addr:08x}", section))
    return sorted(rows, key=lambda row: (-row[2], row[3], row[4]))


if __name__ == "__main__":
    writer = csv.writer(sys.stdout, lineterminator="\n")
    writer.writerow(["section", "kind", "bytes", "address_hex", "name"])
    writer.writerows(inventory(Path(sys.argv[1])))
