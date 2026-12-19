#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Run the existing device builder and keep its memory and provenance checks together."""
import os
from pathlib import Path
import subprocess
import sys

import shroom_budget
import shroom_version


def source():
    try:
        # firmware.json and the card builder's temporary copy are generated.
        status = subprocess.check_output(
            ["git", "status", "--porcelain", "--untracked-files=normal", "--", ".",
             ":(exclude)firmware.json", ":(exclude)build-card-firmware.json.keep"])
        if not status:
            return subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        pass
    return "unverified"


def main(args):
    variant = "card" if os.environ.get("LOOM_CARD") == "1" else "standard"
    requested = args[args.index("--release") + 1]
    current = shroom_version.version()
    if requested not in (current, current + "-next", "0.0.0-pr"):
        raise SystemExit(f"Use SHROOM_VERSION ({current}) or {current}-next for this source tree")
    if shroom_version.check():
        return 1
    commit = source()
    path = Path("build") / f"shroom-{variant}.log"
    path.parent.mkdir(exist_ok=True)
    with path.open("w") as log:
        def emit(line):
            print(line, file=log, flush=True)
            print(line, flush=True)

        emit("SHROOM source " + commit)
        with subprocess.Popen([sys.executable, "base/tools/build.py", "app", *args],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              text=True, errors="replace") as process:
            for line in process.stdout:
                emit(line.rstrip())
        if process.returncode:
            return process.returncode
        rc = shroom_budget.main(["budget", variant, "app/build/sizes.json", str(path)])
        if rc:
            return rc
        if source() != commit:
            raise SystemExit("Source changed during build")
        emit("SHROOM budget passed")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
