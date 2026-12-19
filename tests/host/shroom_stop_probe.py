# SPDX-License-Identifier: MPL-2.0
"""Run the sequencer tests and two STOP / scene ordering checks in a temporary build.

By default test the current sources. --experiment clears all cues on STOP in a
temporary copy only. This experiment does not distinguish DROP from Arrange.
"""
import argparse
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]

# Reuse the host fixture and run each check separately because CHECK exits on failure.
PROBE = r"""
#define main sequencer_tests
#include "seq_test.c"
#undef main

int main(int argc, char **argv)
{
    if (argc == 1)
        return sequencer_tests();

    cur = argv[1];
    const int newer = !strcmp(cur, "cue-after-stop");
    reset();
    P.scene[1].used = P.scene[2].used = 1;
    start();
    run(L16);
    seq_cue_scene(&S, 1, 0);
    CHECK(S.scene == 0 && S.cue == 1);

    /* STOP and START reach the sequencer before its next audio update. */
    seq_stop(&S);
    if (newer)
        seq_cue_scene(&S, 2, 0);
    seq_start(&S, 1);
    run(L16);
    CHECK(S.playing && S.scene == (newer ? 2 : 0) && S.cue == 0xFF);
    printf("ok %s\n", cur);
    return 0;
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--experiment", action="store_true", help="try clearing all cues at seq_stop")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        case, exe = tmp / "probe.c", tmp / "probe"
        case.write_text(PROBE)
        src = ROOT / "app/seq/seq.c"
        if args.experiment:
            code = src.read_text()
            anchor = "    s->req_stop = 1;"
            if code.count(anchor) != 1 or anchor not in code.partition("void seq_stop(")[2].partition("\n}")[0]:
                raise SystemExit("Unexpected seq_stop implementation. Recheck the experiment.")
            src = tmp / "experiment.c"
            src.write_text(code.replace(anchor, "    s->cue = 0xFF;\n" + anchor))
            print("EXPERIMENT: clear all cues in a temporary seq_stop copy", flush=True)

        subprocess.run([*shlex.split(os.environ.get("CC", "cc")), "-O2", "-ffp-contract=off",
                        "-std=c99", "-Wall", "-Wextra", "-Wdouble-promotion", "-Werror",
                        "-DPLAT_HOST", "-Iapp", "-Iapp/seq", "-Iapp/dsp", "-Ibase/include",
                        "-Itests/host", "-o", exe, case, src, "app/seq/pattern.c"], cwd=ROOT, check=True)
        results = [subprocess.run([exe, *params], cwd=tmp).returncode
                   for params in ([], ["cue-before-stop"], ["cue-after-stop"])]
        return int(any(results))


if __name__ == "__main__":
    raise SystemExit(main())
