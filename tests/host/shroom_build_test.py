#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Offline regression tests for package identity, provenance and resource limits."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import shroom_budget as budget
import shroom_version as version


class HelpCards(unittest.TestCase):
    def test_generic_help_removed(self):
        app = Path(__file__).resolve().parents[2] / "app"
        self.assertNotIn("gen_cards.py", (app / "fm1.toml").read_text())
        pages = (app / "pages.c").read_text()
        self.assertNotIn('include "cards.h"', pages)
        self.assertNotIn("hold a button for help", pages)
        self.assertNotIn("card_unpack(", pages)
        self.assertNotIn("ui.card", (app / "ui.c").read_text())


class Checks(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        self.log = root / "build.log"
        self.sizes = root / "sizes.json"
        self.ver = root / "version"
        self.table = root / "table"
        self.table.write_text("| 0.4.7b | FM-1_10000407 | old |\n")
        self.ver.write_text("0.4.8")
        files = patch.multiple(version, TABLE=self.table, VERSION_FILE=self.ver)
        files.start()
        self.addCleanup(files.stop)
        self.sizes.write_text(json.dumps(dict(flash=595116, app_slot=597948,
                                              ramtext=15804, ram=96680, pool=371104)))
        self.source = "abc0" * 10
        self.text = (f"SHROOM source {self.source}\n"
                     "  ok    image 595116 B; SRAM 483592 B of 487168: RAM code 15804 B, "
                     ".data+.bss 96680 B, pool 371104 B; free 3576 B (1520 kept spare)\n"
                     "package  app/build/loom-0.4.8.fwsc  723220 B, identity FM-1_10000408\n"
                     "build    AABB1122  (FM1B_BUILD)\nSHROOM budget passed\n")
        self.log.write_text(self.text)

    def test_check(self):
        self.assertEqual(version.check(), 0)
        for v in ("0.4.1", "0.4.7", "0.4.7b", "0.4.8-next", "00.4.8", "0.4.100"):
            self.ver.write_text(v)
            self.assertNotEqual(version.check(), 0)

    def test_record(self):
        version.record(self.log, "A|B")
        self.assertIn(f"{self.source} | Standard | A/B", self.table.read_text())
        with self.assertRaises(SystemExit):
            version.record(self.log)
        self.log.write_text(self.text.replace("loom-", "loom-card-").replace("_10", "_16"))
        with self.assertRaises(SystemExit):
            version.record(self.log)
        version.record(self.log, variant="m-card")
        self.assertIn("FM-1_16000408", self.table.read_text())

    def test_register_and_advance(self):
        # Even a card-only release reserves the number for both builds.
        self.log.write_text(self.text.replace("loom-", "loom-card-").replace("_10", "_16"))
        version.record(self.log, variant="m-card")
        self.assertEqual(version.check(), 1)
        self.log.write_text(self.text)
        version.record(self.log)
        self.assertEqual(version.check(), 1)
        self.ver.write_text("0.4.9")
        self.assertEqual(version.check(), 0)

    def test_bad_log(self):
        for text in [self.text * 2, self.text.replace(self.source, "unverified"),
                     self.text.replace("_10", "_16"), self.text.replace("passed", "failed"),
                     self.text.replace("0.4.8", "0.4.7"), self.text.replace("0.4.8", "0.4.8-next")]:
            self.log.write_text(text)
            with self.assertRaises(SystemExit):
                version.record(self.log)

    def test_measure(self):
        m = budget.measure(self.sizes, self.log, "standard")
        self.assertEqual((m["flash"], m["sram"]), (2832, 2056))
        with self.assertRaises(ValueError):
            budget.measure(self.sizes, self.log, "card")
        for text in ["", self.text * 2, self.text.replace("595116", "595115"),
                     self.text.replace("3576", "3575")]:
            self.log.write_text(text)
            with self.assertRaises(ValueError):
                budget.measure(self.sizes, self.log, "standard")

    def test_boundaries(self):
        limits = dict(flash_fail=1024, flash_warn=4096, sram_fail=512, sram_warn=2048)
        for flash, sram, status in [(4096, 2048, "ok"), (4095, 2047, "warn"),
                                    (1024, 512, "warn"), (1023, 511, "FAIL")]:
            rows = budget.judge(dict(flash=flash, sram=sram), limits)
            self.assertEqual([r[2] for r in rows], [status, status])


if __name__ == "__main__":
    unittest.main()
