#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/lintcmp.py: two stub lints with a KNOWN difference over a small corpus, so that the tool
fails here if it stops reporting a newly refused file, a newly refused line or a newly clean line, or classifies a
newly clean line at the wrong site."""

import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import lintcmp  # noqa: E402

STUB = '''
def lint_vpr(text, map_text, name, map_name):
    out = []
    for i, line in enumerate(text.split("\\n"), start=1):
        for word in {words!r}:
            if word in line:
                out.append(f"{{name}}:{{i}}: stub refuses {{word}}")
    return out
'''

RAISING = '''
def lint_vpr(text, map_text, name, map_name):
    raise ValueError("boom")
'''


def write_lint(root: Path, name: str, words) -> Path:
    d = root / name
    d.mkdir()
    (d / "lint_viper.py").write_text(STUB.format(words=tuple(words)))
    return d


class LintCmpTests(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.addCleanup(self._tmp.cleanup)
        corpus = self.root / "corpus"
        corpus.mkdir()
        self.corpus = corpus
        # a.vpr: refused by BASE only (a guard line); b.vpr: refused by NEW only (a clean file newly refused); c.vpr: clean under both;
        # d.vpr: refused by both on one line, NEW also refuses a second line (a line newly refused in a refused file)
        (corpus / "a.vpr").write_text("method m()\n  ensures forall k: Int :: x ==> ((len(member(r, 0)) == 1) && P)\nOLDBAD\n")
        (corpus / "b.vpr").write_text("method m()\n  ensures x\nNEWBAD\n")
        (corpus / "c.vpr").write_text("method m()\n  ensures x\n")
        (corpus / "d.vpr").write_text("BOTH\nNEWBAD\n")
        (corpus / "e.vpr").write_text("  assert acc(c.v_int, 1 / 2) OLDBAD\n  ensures old[l](a) OLDBAD\n")
        self.base = write_lint(self.root, "base", ("OLDBAD", "BOTH"))
        self.new = write_lint(self.root, "new", ("NEWBAD", "BOTH"))

    def run_tool(self, *argv):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rc = lintcmp.run([*argv])
        return rc, out.getvalue()

    def test_a_file_newly_refused_fails_the_run_and_is_named(self):
        rc, out = self.run_tool("--base", str(self.base), "--new", str(self.new), str(self.corpus))
        self.assertEqual(rc, 1, out)
        self.assertIn("NEWLY REFUSED FILE", out)
        self.assertIn("b.vpr", out)
        self.assertIn("files newly refused 1", out)

    def test_the_counts_are_the_known_set_difference(self):
        rc, out = self.run_tool("--base", str(self.base), "--new", str(self.new), str(self.corpus))
        # base lines: a:3, e:1, e:2, d:1 ; new lines: b:3, d:1, d:2  -> new-not-in-base 2 (b:3, d:2); gone 3 (a:3, e:1, e:2)
        self.assertIn("base 4 problem lines, new 3", out)
        self.assertIn("new-not-in-base 2", out)
        self.assertIn("gone 3", out)
        self.assertIn("files newly clean 2", out)

    def test_newly_clean_lines_are_classified_by_site(self):
        rc, out = self.run_tool("--base", str(self.base), "--new", str(self.new), str(self.corpus))
        self.assertIn("amount 1", out)
        self.assertIn("kept-flag 1", out)
        self.assertIn("other 1", out)

    def test_identical_lints_are_a_zero_difference_and_succeed(self):
        rc, out = self.run_tool("--base", str(self.base), "--new", str(self.base), str(self.corpus))
        self.assertEqual(rc, 0, out)
        self.assertIn("new-not-in-base 0; gone 0", out)

    def test_a_line_newly_refused_in_a_refused_file_fails_only_under_strict_lines(self):
        only_d = self.root / "only_d"
        only_d.mkdir()
        (only_d / "d.vpr").write_text("BOTH\nNEWBAD\n")
        rc, _ = self.run_tool("--base", str(self.base), "--new", str(self.new), str(only_d))
        self.assertEqual(rc, 0)
        rc, out = self.run_tool("--base", str(self.base), "--new", str(self.new), "--strict-lines", str(only_d))
        self.assertEqual(rc, 1, out)

    def test_skip_leaves_matching_paths_unjudged(self):
        rc, out = self.run_tool("--base", str(self.base), "--new", str(self.new), "--skip", r"b\.vpr", str(self.corpus))
        self.assertEqual(rc, 0, out)
        self.assertIn("files 4;", out)

    def test_out_prefix_writes_the_four_sorted_line_files(self):
        prefix = self.root / "o"
        self.run_tool("--base", str(self.base), "--new", str(self.new), "--out", str(prefix), str(self.corpus))
        gone = Path(f"{prefix}.0.GONE").read_text().splitlines()
        new = Path(f"{prefix}.0.NEW").read_text().splitlines()
        self.assertEqual(len(gone), 3)
        self.assertEqual(len(new), 2)
        self.assertEqual(gone, sorted(gone))
        self.assertTrue(any("b.vpr:3:" in x for x in new))
        self.assertEqual(len(Path(f"{prefix}.0.base").read_text().splitlines()), 4)

    def test_a_lint_that_raises_is_a_problem_line_not_a_clean_file(self):
        raising = self.root / "raising"
        raising.mkdir()
        (raising / "lint_viper.py").write_text(RAISING)
        rc, out = self.run_tool("--base", str(self.base), "--new", str(raising), str(self.corpus / "c.vpr"))
        self.assertEqual(rc, 1, out)
        self.assertIn("NEWLY REFUSED FILE", out)
        self.assertIn("raised ValueError", out)

    def test_without_new_only_the_base_lint_judges_and_the_reference_lines_are_written(self):
        prefix = self.root / "ref"
        rc, out = self.run_tool("--base", str(self.base), "--out", str(prefix), str(self.corpus))
        self.assertEqual(rc, 0, out)
        self.assertIn("base 4 problem lines, new 4", out)
        self.assertEqual(len(Path(f"{prefix}.0.base").read_text().splitlines()), 4)
        self.assertEqual(Path(f"{prefix}.0.GONE").read_text(), "")

    def test_the_job_count_changes_nothing_but_the_speed(self):
        rc1, out1 = self.run_tool("--base", str(self.base), "--new", str(self.new), "--jobs", "1", str(self.corpus))
        rc2, out2 = self.run_tool("--base", str(self.base), "--new", str(self.new), "--jobs", "2", str(self.corpus))
        self.assertEqual((rc1, out1), (rc2, out2))

    def test_the_job_count_defaults_to_the_environment_then_one(self):
        self.assertEqual(lintcmp.job_count(3), 3)
        with mock.patch.dict("os.environ", {"CERASTES_JOBS": "5"}):
            self.assertEqual(lintcmp.job_count(None), 5)
        with mock.patch.dict("os.environ", {}, clear=True):
            self.assertEqual(lintcmp.job_count(None), 1)

    def test_two_lints_that_differ_in_their_run_tests_each_see_their_own(self):
        """A lint imports `run_tests` from its own directory (its table of Viper error ids is one: `MAP_ERROR_IDS`).  Loading two lints in one process must not give the second the first's module (it used to: the
        differential of a change to that table judged both lints by the base's)."""
        sibling = "IDS = {ids!r}\n"
        lint = ("import run_tests as rt\n"
                "def lint_vpr(text, map_text, name, map_name):\n"
                "    return [f\"{name}:1: knows {sorted(rt.IDS)}\"]\n")
        for d, ids in ((self.base, ("old.id",)), (self.new, ("new.id",))):
            (d / "run_tests.py").write_text(sibling.format(ids=ids))
            (d / "lint_viper.py").write_text(lint)
        sys.modules.pop("run_tests", None)
        try:
            lintcmp._LINT_CACHE.clear()
            base, new = lintcmp.load_lint(str(self.base), "base"), lintcmp.load_lint(str(self.new), "new")
            self.assertEqual(base.lint_vpr("", "", "f", "m"), ["f:1: knows ['old.id']"])
            self.assertEqual(new.lint_vpr("", "", "f", "m"), ["f:1: knows ['new.id']"])
            # the other order, and the module the lints leave behind is none (the next import finds its own sibling)
            lintcmp._LINT_CACHE.clear()
            new, base = lintcmp.load_lint(str(self.new), "new2"), lintcmp.load_lint(str(self.base), "base2")
            self.assertEqual(new.lint_vpr("", "", "f", "m"), ["f:1: knows ['new.id']"])
            self.assertEqual(base.lint_vpr("", "", "f", "m"), ["f:1: knows ['old.id']"])
            self.assertNotIn("run_tests", sys.modules)
            # a `run_tests` that the process already holds (from another directory) is not the lint's either
            import types
            foreign = types.ModuleType("run_tests")
            foreign.IDS = {"foreign.id"}
            sys.modules["run_tests"] = foreign
            lintcmp._LINT_CACHE.clear()
            base = lintcmp.load_lint(str(self.base), "base3")
            self.assertEqual(base.lint_vpr("", "", "f", "m"), ["f:1: knows ['old.id']"])
            self.assertIs(sys.modules["run_tests"], foreign)  # the process's own module is back where it was
            # a sibling that lives in the lint's own directory and is already loaded stays shared (`scripts/lint_mutate.py` loads the lint beside it by this function)
            (self.new / "helper_mod.py").write_text("X = 1\n")
            (self.new / "lint_viper.py").write_text("import helper_mod\ndef lint_vpr(t, m, n, mn):\n    return [f'{n}:1: {helper_mod.X}']\n")
            own = types.ModuleType("helper_mod")
            own.__file__ = str(self.new / "helper_mod.py")
            sys.modules["helper_mod"] = own
            try:
                lintcmp._LINT_CACHE.clear()
                new = lintcmp.load_lint(str(self.new), "new3")
                self.assertIs(sys.modules["helper_mod"], own)
                self.assertIs(new.helper_mod, own)
            finally:
                sys.modules.pop("helper_mod", None)
            # the tool end to end: the two lints' lines differ, so every file is a line the new lint adds and the base's is gone
            rc, out = self.run_tool("--base", str(self.base), "--new", str(self.new), str(self.corpus))
            self.assertIn("new-not-in-base 5", out)
            self.assertIn("gone 5", out)
        finally:
            lintcmp._LINT_CACHE.clear()
            sys.modules.pop("run_tests", None)

    def test_a_missing_lint_or_corpus_is_a_usage_error(self):
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            self.assertEqual(lintcmp.run(["--base", str(self.root / "nope"), "--new", str(self.new), str(self.corpus)]), 2)
            self.assertEqual(lintcmp.run(["--base", str(self.base), "--new", str(self.new), str(self.root / "nocorpus")]), 2)


if __name__ == "__main__":
    unittest.main()
