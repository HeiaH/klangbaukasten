#!/bin/sh
# Run after the release host build, from the repository root.
set -eu
out=${1:-build/shroom-boot-check}
host=app/build/host/loom_host
python3 tests/host/shroom_font.py
for scenario in shroom_boot res shroom_workshop shroom_latch shroom_navigation; do
    mkdir -p "$out/$scenario"
    "$host" "tests/scenarios/$scenario.xy" "$out/$scenario"
done
# Catch accidental reintroduction of the extra optimizer passes from 0.4.5.
if grep -Eq 'machine-outliner-reruns|outliner-leaf-descendants|tail-merge-(size|threshold)' build.sh; then
    echo 'Review changed FM-1 compiler settings before a hardware test' >&2
    exit 1
fi
echo 'Host checks passed. Hardware boot and USB resource transfer still require an FM-1.'
