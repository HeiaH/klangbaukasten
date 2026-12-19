#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Run from the repository root. Keep the hardware app and its output untouched.
set -eu
root=$(git rev-parse --show-toplevel)
cd "$root"
lab="$root/tests/ux/home038"
rev=a3c46ec616798937955528065de0b72b9884d9be
test "$(git -C base rev-parse HEAD)" = "$(git rev-parse "$rev:base")" || {
    echo 'Check the base submodule revision for 0.4.37' >&2
    exit 1
}
dest="$root/build/ux-home038"
mkdir -p "$dest"
work=$(mktemp -d "$dest/study.XXXXXX")
mkdir "$work/src" "$work/check"
git archive "$rev" app tools build.sh firmware.json SHROOM_VERSION tests/host/instr_count.h \
    docs/img/screen-beat-playing.png tests/host/shroom_start.xy \
    tests/scenarios/shroom_nav_map.xy tests/scenarios/shroom_quick_edit.xy >"$work/base.tar"
cd "$work/src"
tar -xf "$work/base.tar"
ln -s "$root/base" base
# The new directory is below the main repository. Apply relative to this directory only.
patch --batch --fuzz=0 -p1 < "$lab/home.patch"
sh build.sh --host
host=app/build/host/loom_host
"$host" tests/scenarios/shroom_nav_map.xy "$work/check"
"$host" "$lab/lights.xy" "$work/check"
"$host" tests/scenarios/shroom_quick_edit.xy "$work/check"
SHROOM_START=1 "$host" tests/host/shroom_start.xy "$work/check"
sh build.sh --web
python3 "$lab/wrap.py" "$work" "$dest"
echo "Preview: $dest/index.html"
echo "Host images: $work/check"
