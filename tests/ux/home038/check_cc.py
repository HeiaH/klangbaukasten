# SPDX-License-Identifier: MPL-2.0
"""Check the isolated size experiment against the original MIDI label table."""
from pathlib import Path
import os
import subprocess
import tempfile

lab = Path(__file__).resolve().parent
source = Path("app/dsp/synth.c")
revision = "ffe0c85"
original = subprocess.check_output(["git", "show", f"{revision}:{source}"], text=True)
header = subprocess.check_output(["git", "show", f"{revision}:app/dsp/synth.h"], text=True)
count = next(line for line in header.splitlines() if line.startswith("#define NMIDI_CC "))
table = next(line for line in original.splitlines() if line.startswith("static const char *const MIDI_CC_N["))

with tempfile.TemporaryDirectory() as directory:
    work = Path(directory)
    (work / source).parent.mkdir(parents=True)
    (work / source).write_text(original)
    subprocess.run(["patch", "--batch", "--fuzz=0", "-p1", "-i", str(lab / "cc-labels.patch")],
                   cwd=work, check=True)
    updated = (work / source).read_text()
    start = updated.index("static const char *midi_cc_name(")
    end = updated.index("\n}", start) + 2
    test = "#include <string.h>\n" + count + "\n" + table + "\n" + updated[start:end] + """
int main(void)
{
    const char *saved[NMIDI_CC];
    for (int i = 0; i < NMIDI_CC; ++i)
        saved[i] = midi_cc_name(i);
    for (int x = 255; x >= 0; --x) {
        int i = x % NMIDI_CC;
        if (midi_cc_name(x) != saved[i] || strcmp(saved[i], MIDI_CC_N[i])) return 1;
    }
    return 0;
}
"""
    (work / "test.c").write_text(test)
    subprocess.run([os.environ.get("CC", "cc"), "-std=c11", "-O2", "-Wall", "-Wextra",
                    "-Werror", "test.c", "-o", "check"], cwd=work, check=True)
    subprocess.run([str(work / "check")], check=True)
    print("All 256 CC input bytes match the original labels and keep stable pointers.")
