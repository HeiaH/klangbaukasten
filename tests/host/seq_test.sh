#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# LOOM-8 sequencer tests: build and run tests/host/seq_test.c against seq.c and pattern.c (no libm,
# no synth: the sequencer only needs synth.h's enums).
#   sh tests/host/seq_test.sh
set -eu
cd "$(dirname "$0")/../.."
CC="${CC:-cc}"
mkdir -p build/host
# The SHROOM probes include the same sequencer fixture with their own main.
for test in seq_test shroom_record_probe shroom_preview_probe shroom_rhythm_probe shroom_live_clock_probe; do
    $CC -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DPLAT_HOST \
        -Iapp -Iapp/seq -Iapp/dsp -Ibase/include \
        -o "build/host/$test" "tests/host/$test.c" app/seq/seq.c app/seq/pattern.c
    "build/host/$test"
done
