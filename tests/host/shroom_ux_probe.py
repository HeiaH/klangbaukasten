# SPDX-License-Identifier: MPL-2.0
"""Read-only FM-1 navigation probes. Run on a built Standard host from the repository root.

The report measures the specified 0.5 goals. Observed differences on 0.4.26 are
intentional findings, not assertions that future firmware must retain the bugs.
Use --strict for a nonzero exit on any unmet goal. An invalid starting state,
unknown command or host failure always fails the probe.
"""
import argparse
import csv
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
T3 = "turn ALGO 2\nexpect trk 3"
PITCH = "press HOME\ntap SEL\nrelease HOME\nexpect trk 9"
SCENES = """bpm 120
scenedef 1 1 1 1 1 1 1 1 1
scenedef 2 2 1 1 1 1 1 1 1
press HOME
tap FX
release HOME
expect page Throws
turn PRESET 1
tap PLAY
wait 120"""
DROP = SCENES + "\ntapkey w15\nexpect dropready 1\nexpect scene 1"


def origins():
    # Physical navigation, not a direct write of ui.page. T1 and T3 in NEW.
    for family, pages in {
        "HOME": "Arrange Song", "SEQ": "Steps Feel",
        "EDIT": "Engine Notes Output", "KNIT": "Engine Osc_2 Mod Levels Notes Output",
        "ENV": "Amp_env Filter Filter_env Mod_env_1 Mod_env_2",
        "FX": "Insert_1 Insert_2 Sends Throws", "LFO": "LFO", "ARP": "Players Weave",
        "GLO": "Mix FX_I FX_II Master_EQ Master_FX Master_filter Master_out LFO",
        "COND": "Engine Routing Follow Band Harmony",
        "KIT": "Engine Sound Sends", "PAD": "Amp_env Filter Filter_env Kit_filter",
    }.items():
        if family == "KNIT":
            start = T3 + "\nknob 3 engine 0\nwait 60\ntap EDIT"
        elif family in ("KIT", "PAD"):
            start = "expect trk 1\ntap " + ("EDIT" if family == "KIT" else "ENV")
        else:
            start = T3 + "\n" + (PITCH if family == "COND" else "tap " + family)
        for page in pages.split():
            yield family + "/" + page, start + "\nexpect page " + page
            start += "\nturn SELECT 1"


def probes():
    for name, source in origins():
        # Avoid a false success on Throws itself by jumping to a different target.
        button, page = ("ENV", "Notes") if name == "FX/Throws" else ("FX", "Throws")
        for running in (0, 1):
            for reverse in (0, 1):
                prefix = "tap PLAY\nwait 100\n" if running else ""
                release = f"release HOME\nrelease {button}" if reverse else f"release {button}\nrelease HOME"
                yield ("pages", f"{name} run={running} reverse={reverse}",
                       prefix + source + f"\nexpect playing {running}",
                       f"press HOME\npress {button}\n{release}",
                       f"page {page}", f"playing {running}", "tkmiss 0")
    for action, gesture in [("stop", ""), ("cancel", "tapkey b10"), ("back", "tapkey w14")]:
        yield ("stage", action, DROP + "\n" + gesture,
               "tap PLAY\nwait 100\nexpect playing 0\nexpect dropready 0\nexpect scene 1\ntap PLAY\nwait 100",
               "scene 1", "dropready 0")
    yield ("stage", "leave-drop", DROP, "tap ENV\nexpect page Amp_env", "dropready 1")
    yield ("stage", "leave-macro", SCENES + "\nturn K1 15\nexpect buildlevel 15",
           "tap ENV\nexpect page Amp_env", "buildlevel 15")
    yield ("stage", "stop-macro", SCENES + "\nturn K1 15\nexpect buildlevel 15",
           "tap PLAY\nwait 100\nexpect playing 0", "buildlevel 0")
    for name, setup in [
        ("list", "tap SEL\nexpect listopen 1"),
        ("held-note", "key w0 down\nwait 80\nexpect gridplay 1"),
        ("write-step", "tap SEQ\nwait 450\nexpect gridplay 0\nkey w0 down\nwait 80"),
    ]:
        suffix = "" if name == "list" else "\nkey w0 up\nwait 100"
        yield ("overlay", name, T3 + "\n" + setup,
               "press HOME\ntap FX\nrelease HOME" + suffix, "page Throws", "listopen 0", "tkmiss 0")
    yield ("return", "pitch-from-filter", T3 + "\ntap ENV\nturn SELECT 1\nexpect page Filter\n" + PITCH,
           "press HOME\ntap SEL\nrelease HOME", "trk 3", "page Filter")
    yield ("return", "pitch-from-live", T3 + "\ntap SEQ\ntap SEQ\nexpect keysmode 1\n" + PITCH,
           "press HOME\ntap SEL\nrelease HOME", "trk 3", "keysmode 1")


def navigation():
    """HOME visits from 45 page/track combinations, with transport on or off."""
    for test in probes():
        if test[0] != "stage":
            yield test
    for name, source in origins():
        group, page = name.split("/")
        track = 9 if group == "COND" else 1 if group in ("KIT", "PAD") else 3
        for key, target in [(1, "Harmony"), (2, "Band")]:
            if page == target:
                continue  # no detour to the page already on screen
            for running in (0, 1):
                prefix = "tap PLAY\nwait 60\n" if running else ""
                setup = prefix + source + f"\nexpect trk {track}"
                for pinned in (False, True):
                    def visit(k):
                        if pinned:
                            return ("press HOME\nwait 670\nrelease HOME\nexpect homemap 1\n"
                                    f"tapkey w{k}\nexpect homemap 0")
                        return f"press HOME\nkey w{k} down\nrelease HOME\nkey w{k} up"

                    gesture = f"{visit(key)}\nexpect page {target}\nexpect trk 9\n{visit(0)}"
                    label = f"{name} -> {target} run={running} pinned={pinned}"
                    yield ("visits", label, setup, gesture, f"trk {track}", f"page {page}",
                           f"playing {running}", "tkmiss 0", "wireons 0")


def baseline():
    """Replay the measured 0.4.26 table. This snapshot includes intentional rejections."""
    sources = dict(origins())
    with (ROOT / "docs/SHROOM-050-HOME.csv").open(encoding="utf-8") as file:
        header, *rows = csv.reader(file)
    buttons = ["FX", "SEL", "ENV", "LFO", "EDIT", "GLO", "SAVE", "ARP", "SEQ"]
    if header[1:] != ["HOME + " + b for b in buttons] or [r[0] for r in rows] != list(sources):
        raise SystemExit("Unexpected HOME snapshot axes")
    for name, *expected in rows:
        if len(expected) != len(buttons):
            raise SystemExit("Incomplete HOME snapshot: " + name)
        for button, value in zip(buttons, expected):
            if value == "SPORE?":
                target = ["ask 1"]
            elif value.startswith("Learn T"):
                target = ["learning " + value[7:]]
            else:
                track, page = value.split(" · ")
                target = ["trk " + ("9" if track == "COND" else track[1:]),
                          "page " + page.replace(" ", "_"), "learning 0", "ask 0"]
            for running in (0, 1):
                prefix = "tap PLAY\nwait 100\n" if running else ""
                setup = prefix + sources[name] + f"\nexpect playing {running}"
                for first, last in [(button, "HOME"), ("HOME", button)]:
                    gesture = f"press HOME\npress {button}\nrelease {first}\nrelease {last}"
                    label = f"{name} HOME+{button} run={running} up={first}"
                    yield ("0.4.26", label, setup, gesture, *target, f"playing {running}", "tkmiss 0")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--host", type=Path, default=ROOT / "app/build/host/loom_host")
    parser.add_argument("--strict", action="store_true")
    parser.add_argument("--verbose", action="store_true")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--navigation", action="store_true", help="0.4.28 HOME visits and returns")
    mode.add_argument("--baseline", action="store_true", help="compare only the 0.4.26 HOME table")
    opts = parser.parse_args()
    totals = {}
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "probe.xy"
        cases = baseline() if opts.baseline else navigation() if opts.navigation else probes()
        for group, name, setup, gesture, *checks in cases:
            path.write_text("wait 380\nprojnew\n" + setup + "\n" + gesture + "\n"
                            + "".join(f"expect {x}\n" for x in checks))
            run = subprocess.run([opts.host.resolve(), path, folder], cwd=ROOT, timeout=15,
                                 stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            lines = [s.strip() for s in run.stdout.splitlines() if s.startswith(("  ok ", "FAIL "))]
            bad = [s for s in lines[-len(checks):] if s.startswith("FAIL ")]
            if (len(lines) != path.read_text().count("\nexpect ") or
                    any(s.startswith("FAIL ") for s in lines[:-len(checks)]) or
                    run.returncode != int(bool(bad)) or "LAYOUT " in run.stdout):
                raise SystemExit(f"Invalid probe: {name}\n{path.read_text()}\n{run.stdout}")
            counts = totals.setdefault(group, [0, 0])
            counts[0] += not bad
            counts[1] += 1
            if bad or opts.verbose:
                print(group, name, " | ".join(bad) if bad else "OK")
    for group, (passed, total) in totals.items():
        print(f"{group}: {passed}/{total} goals met")
    return int((opts.strict or opts.baseline or opts.navigation) and any(p != t for p, t in totals.values()))


if __name__ == "__main__":
    raise SystemExit(main())
