#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test of scripts/check_parts.py, of the parts check.sh runs and of the parts the CI workflow fans out over
(decision 0016 item 15).

What it pins, so that a lost test or a lost stage fails here and not in a nightly run nobody reads:
  * the names of the parts, and that the slice of a path is the same everywhere (a pinned sample);
  * the partition: for every N, every test of the tree is in exactly one part, a long test only in `long`, a test added
    in any directory lands in a part by itself, and a partition that loses, doubles or moves a test is found;
  * the stage table against the `step` lines of check.sh, and who runs what;
  * check.sh itself, run in a sandbox whose commands are stubs that log themselves (nothing is built or verified): the
    default run is the whole check, and the parts together run every command of it exactly once, the commands the others
    stand on in every part;
  * the parts that ci_profile.py hands the workflow, against the names check_parts.py accepts;
  * the PR tier in parts (question 656): the parts' selections of the tests whose Silicon runs are, together, the unsplit
    tier's, on the real tree with real change sets; what each part hands run_tests.py; and check.sh's stage list per part.
"""

from __future__ import annotations

import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(HERE))
import check_parts as cp  # noqa: E402
import run_tests as rt  # noqa: E402
import ci_profile  # noqa: E402
import run_selftests as rs  # noqa: E402

CHECK_SH = ROOT / "scripts" / "check.sh"
STEP_RE = re.compile(r'^step "([^"]+)"$', re.M)


def synthetic_tests(count: int = 600) -> list[tuple[str, bool]]:
    areas = ("annotations", "scalar", "memory", "vlibc", "il", "viper-smoke", "brand-new-area")
    tests = [(f"tests/{areas[i % len(areas)]}/case_{i}.c", False) for i in range(count)]
    tests += [(f"tests/long/memory/long_{i}.c", True) for i in range(7)]
    tests += [(f"doc/modules/ROOT/examples/tutorial/ex_{i}.cpp", False) for i in range(40)]
    return tests


class PartNameTests(unittest.TestCase):
    def test_the_names(self):
        self.assertEqual(cp.parse("static"), ("static", 0, 0))
        self.assertEqual(cp.parse("long"), ("long", 0, 0))
        self.assertEqual(cp.parse("tests-3-of-8"), ("tests", 3, 8))
        self.assertEqual(cp.parse("tests-64-of-64"), ("tests", 64, 64))

    def test_what_is_not_a_part(self):
        for name in ("", " ", "Static", "static ", "static\n", "tests", "tests-0-of-8", "tests-9-of-8", "tests-1-of-0",
                     "tests-1-of-65", "tests-01-of-8", "tests-1-of-08", "tests--1-of-8", "tests-1-of-8-", "tests-a-of-8",
                     "tests-1-of-8\n", "long-1", "all", "tests-1-of-8 tests-2-of-8", "tests-\u0661-of-8"):
            with self.subTest(name), self.assertRaises(cp.PartError):
                cp.parse(name)

    def test_the_slice_of_a_path_is_pinned(self):
        # the same on every machine and in every run (SHA-256 of the path, 8 bytes, modulo N, plus 1): a change of this
        # function moves tests between jobs, which is harmless but must be a decision
        self.assertEqual([cp.slice_of(p, 8) for p in ("tests/scalar/a.c", "tests/memory/b.cpp", "doc/x.c")], [1, 1, 2])
        self.assertEqual(cp.slice_of("anything", 1), 1)
        for n in (1, 2, 7, 8, 64):
            for i in range(200):
                self.assertTrue(1 <= cp.slice_of(f"tests/x/{i}.c", n) <= n)


class PartitionTests(unittest.TestCase):
    def test_a_partition_for_every_n(self):
        tests = synthetic_tests()
        names = [n for n, _ in tests]
        longs = frozenset(n for n, long in tests if long)
        for n in list(range(1, 17)) + [64]:
            with self.subTest(n=n):
                self.assertEqual(cp.partition_problems(names, n, longs), [])
                self.assertEqual(cp.verify([n], tests), [])
                shares = [cp.select_tests(f"tests-{k}-of-{n}", tests) for k in range(1, n + 1)] + [cp.select_tests("long", tests)]
                self.assertEqual(sorted(sum(shares, [])), sorted(names))
                self.assertEqual(cp.select_tests("static", tests), [])
                self.assertEqual(shares[-1], sorted(longs))

    def test_a_long_test_is_in_long_only(self):
        tests = synthetic_tests()
        for n in (1, 3, 8):
            for k in range(1, n + 1):
                self.assertFalse([t for t in cp.select_tests(f"tests-{k}-of-{n}", tests) if "/long/" in t])
        self.assertTrue(all("/long/" in t for t in cp.select_tests("long", tests)))

    def test_a_new_test_lands_in_a_part(self):
        # a directory that no part knows: the rule is a hash of the path, there is nothing to forget to list
        tests = synthetic_tests() + [("tests/area-that-does-not-exist-yet/deep/er/t.cpp", False)]
        for n in (2, 8):
            part = cp.part_of("tests/area-that-does-not-exist-yet/deep/er/t.cpp", False, n)
            self.assertIn("tests/area-that-does-not-exist-yet/deep/er/t.cpp", cp.select_tests(part, tests))
            self.assertEqual(cp.verify([n], tests), [])

    def test_a_partition_that_loses_a_test_is_found(self):
        tests = synthetic_tests()
        names = [n for n, _ in tests]
        longs = frozenset(n for n, long in tests if long)
        real = cp.select_tests

        def drop(part, tests):
            return [t for t in real(part, tests) if t != names[10]]

        def double(part, tests):
            out = real(part, tests)
            return out + ([names[10]] if part == "tests-1-of-4" and names[10] not in out else [])

        def move(part, tests):
            out = [t for t in real(part, tests) if t != names[10]]
            return out + ([names[10]] if part == "static" else [])

        def invent(part, tests):
            return real(part, tests) + (["tests/ghost.c"] if part == "tests-2-of-4" else [])

        def long_in_a_slice(part, tests):
            return real(part, tests) + ([sorted(longs)[0]] if part == "tests-3-of-4" else [])
        for what, fn in (("a lost test", drop), ("a doubled test", double), ("a moved test", move),
                         ("a test that is not in the tree", invent), ("a long test in a slice", long_in_a_slice)):
            with self.subTest(what), mock.patch.object(cp, "select_tests", fn):
                self.assertTrue(cp.partition_problems(names, 4, longs), what)
        self.assertTrue(cp.partition_problems(names + [names[0]], 4, longs))  # the full list names a test twice

    def test_the_tree_of_this_repository(self):
        # every test file run_tests.py would select (tests/ and the doc examples), for the counts CI uses and 1 to 9
        problems = cp.verify(cp.default_counts())
        self.assertEqual(problems, [])
        tests = cp.universe()
        self.assertGreater(len(tests), 1000)
        self.assertTrue(any(long for _, long in tests))
        self.assertEqual(len({n for n, _ in tests}), len(tests))
        for platform, names in ci_profile.load_parts().items():
            self.assertIn(len([n for n in names if n.startswith("tests-")]), cp.default_counts())

    def test_the_vir_cases_are_shared_out(self):
        files = [Path(f"build/vir-selftest/case_{i}.vpr") for i in range(777)]
        for n in (1, 2, 3, 8, 13):
            with self.subTest(n=n):
                self.assertEqual(cp.vir_problems(files, n), [])
                shares = [cp.vir_share(f"tests-{k}-of-{n}", files) for k in range(1, n + 1)]
                self.assertEqual(sorted(sum(shares, []), key=str), sorted(files, key=str))
                self.assertEqual(cp.vir_share("static", files), [])
                self.assertEqual(cp.vir_share("long", files), [])
        self.assertTrue(cp.vir_problems(files + [files[0]], 4))

    def test_the_vir_case_count_is_the_one_the_tool_stated(self):
        with tempfile.TemporaryDirectory() as d:
            for i in range(5):
                (Path(d) / f"c{i}.vpr").write_text("x", encoding="utf-8")
                (Path(d) / f"c{i}.vpr.map").write_text("x", encoding="utf-8")
            self.assertEqual(len(cp.vir_files(Path(d), 5)), 5)
            for wrong in (4, 6):
                with self.assertRaises(cp.PartError):
                    cp.vir_files(Path(d), wrong)


class EnvironmentTests(unittest.TestCase):
    def check(self, part, **env):
        cp.validate(part, env)

    def test_a_part_alone(self):
        for part in ("static", "tests-1-of-8"):
            self.check(part)
            self.check(part, CERASTES_LONG="0")
        self.check("long", CERASTES_LONG="1")

    def test_a_part_beside_the_pr_tier_is_valid_except_long(self):
        # question 656: the push and pull-request jobs run static and tests-K-of-N with the base set
        for part in ("static", "tests-1-of-4", "tests-4-of-4"):
            self.check(part, CERASTES_CHECK_BASE="origin/main")
            self.check(part, CERASTES_CHECK_BASE="origin/main", CERASTES_LONG="0")
        self.check("static", CERASTES_CHECK_BASE="")
        # the PR tier never runs the long tier, whichever way CERASTES_LONG is set
        for long_tier in ("1", "0", None):
            with self.subTest(long_tier=long_tier), self.assertRaises(cp.PartError):
                self.check("long", CERASTES_CHECK_BASE="x", **({} if long_tier is None else {"CERASTES_LONG": long_tier}))
        with self.assertRaises(cp.PartError):  # the long tier with a part that is not `long` stays refused in the PR tier
            self.check("static", CERASTES_CHECK_BASE="x", CERASTES_LONG="1")

    def test_the_base_is_read_as_check_sh_reads_it(self):
        # `${CERASTES_CHECK_BASE:-}`: unset and empty are the full check, anything else (a blank included) the PR tier
        self.assertEqual([cp.pr_base({}), cp.pr_base({"CERASTES_CHECK_BASE": ""}), cp.pr_base({"CERASTES_CHECK_BASE": " "})],
                         ["", "", " "])
        self.assertEqual(cp.pr_args({}), [])
        self.assertEqual(cp.pr_args({"CERASTES_CHECK_BASE": ""}), [])
        self.assertEqual(cp.pr_args({"CERASTES_CHECK_BASE": "abc"}), ["--pr-base=abc"])

    def test_the_long_tier_belongs_to_the_part_long(self):
        for value in ("0", None):
            with self.assertRaises(cp.PartError):
                self.check("long", **({} if value is None else {"CERASTES_LONG": value}))
        for part in ("static", "tests-2-of-8"):
            with self.assertRaises(cp.PartError):
                self.check(part, CERASTES_LONG="1")

    def test_a_bad_name_is_refused(self):
        with self.assertRaises(cp.PartError):
            self.check("tests-9-of-8")


class SecondPassPartTests(unittest.TestCase):
    """The part `libcxx` (record 0083 item 9): Linux's second pass, `run_tests.py --stdlib=libc++`, which check.sh runs as
    its stage `second pass` (the tests under tests/long in the part `long`)."""

    def test_the_name(self):
        self.assertEqual(cp.parse("libcxx"), ("libcxx", 0, 0))
        for name in ("libc++", "libcxx-1-of-2", "Libcxx", "libcxx "):
            with self.subTest(name), self.assertRaises(cp.PartError):
                cp.parse(name)

    def test_linux_only(self):
        cp.validate("libcxx", {}, "linux")
        cp.validate("libcxx", {"CERASTES_CHECK_BASE": "origin/main"}, "linux")
        with self.assertRaisesRegex(cp.PartError, "Linux's second pass"):
            cp.validate("libcxx", {}, "darwin")
        cp.validate("static", {}, "darwin")
        with self.assertRaisesRegex(cp.PartError, "CERASTES_LONG=1"):
            cp.validate("libcxx", {"CERASTES_LONG": "1"}, "linux")

    def test_its_stages(self):
        ran = [stage for stage in cp.STAGES if cp.runs("libcxx", stage, {})]
        self.assertEqual(ran, [stage for stage, who in cp.STAGES.items() if who in ("all", "second")])
        self.assertIn("second pass", ran)
        self.assertNotIn("tests", ran)  # the pass is its own stage: the part runs it once
        self.assertNotIn("viper lint", ran)  # the pass leaves nothing in build/vpr
        self.assertEqual([p for p in ("static", "long", "libcxx", "tests-1-of-2") if cp.runs(p, "second pass", {})],
                         ["long", "libcxx"])

    def test_the_long_parts_second_pass_is_the_long_tests_it_selects(self):
        tests = [("tests/a/x.cpp", False), ("tests/long/a/y.cpp", True), ("tests/long/a/z.cpp", True)]
        with mock.patch.object(rt, "second_pass_selects", lambda path: path.name != "z.cpp"):
            self.assertEqual(cp.pass_share("long", tests), ["tests/long/a/y.cpp"])
            self.assertEqual(cp.pass_share("libcxx", tests), ["tests/a/x.cpp"])
            for part in ("static", "tests-1-of-2"):
                self.assertEqual(cp.pass_share(part, tests), [])

    def test_the_long_tier_has_cxx_library_tests_for_the_pass(self):
        share = cp.pass_share("long", cp.universe())
        self.assertIn("tests/long/vlibc/string_cxx_strcmp.cpp", share)
        self.assertTrue(all(name.startswith("tests/long/") for name in share), share)

    def test_it_selects_what_the_harness_selects_and_no_long_test(self):
        tests = [("tests/a/x.cpp", False), ("tests/a/y.cpp", False), ("tests/long/a/z.cpp", True)]
        asked = []

        def selects(path):
            asked.append(path)
            return path.name != "y.cpp"
        with mock.patch.object(rt, "second_pass_selects", selects):
            self.assertEqual(cp.select_tests("libcxx", tests), ["tests/a/x.cpp"])
        self.assertEqual(asked, [ROOT / "tests/a/x.cpp", ROOT / "tests/a/y.cpp"])

    def test_on_the_real_tree(self):
        tests = cp.universe()
        share = cp.select_tests("libcxx", tests)
        self.assertGreater(len(share), 100)
        self.assertEqual(share, [name for name, long in tests if not long and rt.second_pass_selects(ROOT / name)])
        self.assertNotIn("tests/scalar/stdlib_libstdcxx_off_type.cpp", share)  # tied
        self.assertIn("tests/il/g1/check1_inc.cpp", share)

    def test_it_hands_run_tests_the_pass_and_its_files(self):
        calls = []
        tests = [("tests/a/x.cpp", False), ("tests/a/y.cpp", False)]
        for base in ("", "origin/main"):
            with self.subTest(base=base), mock.patch.object(rt, "main", lambda argv: calls.append(argv) or 0), \
                    mock.patch.object(rt, "install_stop_handlers"), mock.patch.object(cp, "universe", lambda: tests), \
                    mock.patch.object(rt, "second_pass_selects", lambda path: True), \
                    mock.patch.object(cp, "validate"), mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": base}):
                calls.clear()
                self.assertEqual(cp.main(["second-pass", "libcxx"]), 0)
                prefix = [f"--pr-base={base}"] if base else []
                files = [str(ROOT / name) for name, _ in tests]
                self.assertEqual(calls, [prefix + ["--stdlib=libc++"] + files])
                calls.clear()
                report = "--time-limit-report=build/x.log"
                self.assertEqual(cp.main(["second-pass", "libcxx", report]), 0)
                self.assertEqual(calls, [prefix + ["--stdlib=libc++", report] + files])

    def test_nothing_to_run_and_no_second_pass_of_another_part_are_red(self):
        with mock.patch.object(rt, "main", lambda argv: self.fail("run_tests.py ran")), mock.patch.object(cp, "validate"), \
                mock.patch.object(cp, "universe", lambda: [("tests/a/x.cpp", False)]), \
                mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": ""}):
            with mock.patch.object(rt, "second_pass_selects", lambda path: False):
                self.assertEqual(cp.run_second_pass_of("libcxx"), 1)
            with self.assertRaisesRegex(cp.PartError, "no second pass"):
                cp.run_second_pass_of("tests-1-of-2")
            with self.assertRaisesRegex(cp.PartError, "second pass alone"):
                cp.run_tests_of("libcxx")

    def test_it_has_no_vir_case_and_is_no_slice(self):
        with tempfile.TemporaryDirectory() as d, mock.patch.object(cp, "validate"), \
                mock.patch.object(rt, "main", lambda argv: self.fail("run_tests.py ran")):
            (Path(d) / "a.vpr").write_text("", encoding="utf-8")
            self.assertEqual(cp.run_vir("libcxx", Path(d), 1), 0)
        for n in (1, 4):
            self.assertNotEqual(cp.part_of("tests/a/x.cpp", False, n), "libcxx")


class StageTests(unittest.TestCase):
    PARTS = ("static", "tests-1-of-3", "tests-2-of-3", "tests-3-of-3", "long", "libcxx")

    def test_the_table_is_the_steps_of_check_sh(self):
        steps = STEP_RE.findall(CHECK_SH.read_text(encoding="utf-8"))
        self.assertEqual(steps, list(cp.STAGES), "check.sh's `step` lines and check_parts.STAGES must name the same stages, in order")

    def test_every_stage_is_run_by_the_parts_that_own_it(self):
        for stage, who in cp.STAGES.items():
            runners = [p for p in self.PARTS if cp.runs(p, stage)]
            with self.subTest(stage):
                if who == "all":
                    self.assertEqual(runners, list(self.PARTS))
                elif who == "static":
                    self.assertEqual(runners, ["static"])
                elif who == "second":
                    self.assertEqual(runners, ["long", "libcxx"])
                else:
                    self.assertEqual(who, "slices")
                    self.assertEqual(runners, [p for p in self.PARTS if p not in ("static", "libcxx")])

    def test_an_unknown_stage_is_refused(self):
        with self.assertRaises(cp.PartError):
            cp.runs("static", "no such stage")
        with self.assertRaises(cp.PartError):  # and in the PR tier
            cp.runs("static", "no such stage", {"CERASTES_CHECK_BASE": "x"})

    def test_the_pr_tier_runs_the_stages_of_the_unsplit_pr_tier(self):
        # the unsplit PR tier runs every stage but the token table (check.sh: `if [[ -z "$pr_base" ]]`); a part that ran it
        # would add a stage, and one that dropped another would lose one
        pr = {"CERASTES_CHECK_BASE": "origin/main"}
        for part in ("static", "tests-1-of-4", "tests-4-of-4", "libcxx"):
            for stage in cp.STAGES:
                with self.subTest(part=part, stage=stage):
                    self.assertEqual(cp.runs(part, stage, pr), False if stage == "token table" else cp.runs(part, stage, {}))
        self.assertEqual([s for s in cp.STAGES if not any(cp.runs(p, s, pr) for p in ("static", "tests-1-of-4", "libcxx"))],
                         ["token table"])
        self.assertTrue(cp.runs("static", "token table", {"CERASTES_CHECK_BASE": ""}))

    def test_each_gated_stage_is_gated_in_check_sh(self):
        # the first active line after `step "X"` of a stage that is not for every part is the gate (or, for the tests
        # and the token table, the default branch that sits before it)
        lines = CHECK_SH.read_text(encoding="utf-8").split("\n")
        for i, line in enumerate(lines):
            m = re.match(r'^step "([^"]+)"$', line)
            if not m or cp.STAGES[m.group(1)] == "all":
                continue
            block = []
            for follow in lines[i + 1:]:
                if follow.startswith("step "):
                    break
                block.append(follow)
            text = "\n".join(block)
            # the second pass is Linux's alone: its gate asks the platform too
            platform = re.escape(' && [[ "$(uname -s)" == Linux ]]') if m.group(1) == "second pass" else ""
            self.assertRegex(text, r'(?m)^(if|elif) runs "?' + re.escape(m.group(1)) + r'"?' + platform + r'; then$', m.group(1))
        self.assertIn('elif runs tests; then', "\n".join(lines))


class SandboxTests(unittest.TestCase):
    """check.sh as it is, run on a tree whose commands are stubs that write down what they were asked to do."""

    STUB_PYTHON = """#!{python}
import os, sys
args = sys.argv[1:]
line = "python3 " + " ".join(args)
# SANDBOX_FAIL_LINE: the one command that is exactly this fails (written down first, as every command)
fail_this = os.environ.get("SANDBOX_FAIL_LINE") == line
corpus = os.environ.get("CERASTES_TOKEN_CORPUS")
if corpus:
    line += " [CORPUS=" + corpus + "]"
if os.environ.get("CERASTES_REQUIRE_E2E"):
    line += " [E2E=" + os.environ["CERASTES_REQUIRE_E2E"] + "]"
with open(os.environ["SANDBOX_LOG"], "a", encoding="utf-8") as f:
    f.write(line + "\\n")
# SANDBOX_FAIL_CMD: a command whose line holds this text fails with status 1 (a later stage that is red)
if os.environ.get("SANDBOX_FAIL_CMD") and os.environ["SANDBOX_FAIL_CMD"] in line:
    sys.exit(1)
if fail_this:
    sys.exit(1)
# SANDBOX_LOSE_REPORT=remove|empty|blank: the report of the tests stage is gone, empty or a blank line by the end (it is
# done at the tree report, after the later stages)
how = os.environ.get("SANDBOX_LOSE_REPORT")
if how and args[:2] == ["scripts/edg_tree.py", "describe"]:
    if how == "remove":
        os.remove("build/check-time-limits.txt")
    else:
        with open("build/check-time-limits.txt", "w", encoding="utf-8") as f:
            f.write("" if how == "empty" else "\\n")
lost = [n for n in os.environ.get("SANDBOX_LOST", "").split("\\n") if n]
pass_lost = [n for n in os.environ.get("SANDBOX_PASS_LOST", "").split("\\n") if n]
# the second pass (the unsplit run or a part's): SANDBOX_PASS_STATUS is its status, its report has the names of SANDBOX_PASS_LOST
if args[:2] == ["scripts/check_parts.py", "second-pass"] or args[:2] == ["scripts/run_tests.py", "--stdlib=libc++"]:
    for a in args:
        if a.startswith("--time-limit-report=") and not os.environ.get("SANDBOX_NO_REPORT"):
            with open(a.split("=", 1)[1], "w", encoding="utf-8") as f:
                f.write("".join(n + "\\n" for n in pass_lost))
    sys.exit(int(os.environ.get("SANDBOX_PASS_STATUS", "0")))
# the tests stage (the unsplit run or a part's): SANDBOX_TESTS_STATUS is its status, and with the report option it writes
# the names of SANDBOX_LOST (SANDBOX_NO_REPORT=1: it writes nothing)
if args[:2] == ["scripts/check_parts.py", "run-tests"] or (args[:1] == ["scripts/run_tests.py"] and len(args) > 1
                                                            and args[1].startswith("--pr-base=")
                                                            and "--expect-passed" not in args):
    for a in args:
        if a.startswith("--time-limit-report=") and not os.environ.get("SANDBOX_NO_REPORT"):
            with open(a.split("=", 1)[1], "w", encoding="utf-8") as f:
                f.write("".join(n + "\\n" for n in lost))
    sys.exit(int(os.environ.get("SANDBOX_TESTS_STATUS", "0")))
# the lost tests alone: a PASS line for each name of SANDBOX_ALONE_PASS, a FAIL line for every other lost run
if args[:3] == ["scripts/run_tests.py", "-j", "1"]:
    passing = os.environ.get("SANDBOX_ALONE_PASS", "").split("\\n")
    for n in (pass_lost if "--stdlib=libc++" in args else lost):
        print(("PASS  " if n in passing else "FAIL  ") + n)
    print("PASS  tests/other.c [c23]")
    sys.exit(int(os.environ.get("SANDBOX_ALONE_STATUS", "0")))
if args[:2] == ["scripts/check_parts.py", "runs"] and len(args) == 4:
    # SANDBOX_RUNS_FAIL=MODE:STAGE makes the helper fail when it is asked about STAGE (a crash, a signal, a status, no answer)
    mode, _, stage = os.environ.get("SANDBOX_RUNS_FAIL", "").partition(":")
    if stage == args[3]:
        if mode in ("1", "2"):
            sys.exit(int(mode))
        if mode == "kill":
            os.kill(os.getpid(), 9)
        if mode == "crash":
            raise RuntimeError("injected")
        if mode == "garbage":
            print("maybe")
        sys.exit(0)  # "garbage" (an answer that is neither yes nor no) and "empty" (no answer)
if args[:1] == ["scripts/check_parts.py"] and args[1:2] in (["validate"], ["runs"]):
    sys.path.insert(0, os.environ["REAL_SCRIPTS"])
    import check_parts
    sys.exit(check_parts.main(args[1:]))
if args[:2] == ["scripts/vlibc_tree.py", "resolve"]:
    print("x y")
if args[:2] == ["scripts/regen_vpr.py", "--out"]:
    # what the regeneration writes: a test of the long tier among the others
    for name in ("tests/long/memory/l.c.verify.vpr", "tests/memory/m.c.verify.vpr"):
        path = os.path.join(args[2], name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, "w").close()
if corpus and os.environ.get("SANDBOX_LIST_CORPUS"):
    files = []
    for directory in corpus.split(os.pathsep):
        for here, _, names in os.walk(directory):
            files += [os.path.join(here, n) for n in names]
    files.sort()
    with open(os.environ["SANDBOX_LOG"], "a", encoding="utf-8") as f:
        f.write("corpus files: " + " ".join(files) + "\\n")
sys.exit(0)
"""
    # a stub writes down its command line and, when it is set, the environment variable the harness self-test stage exports
    STUB_SH = '#!/usr/bin/env bash\necho "${0#"$PWD"/}${*:+ $*}${CERASTES_REQUIRE_E2E:+ [E2E=$CERASTES_REQUIRE_E2E]}" >> "$SANDBOX_LOG"\n'
    STUB_VIR = ('#!/usr/bin/env bash\necho "build/cerastes-vir-selftest $*${{CERASTES_REQUIRE_E2E:+ [E2E=$CERASTES_REQUIRE_E2E]}}" >> "$SANDBOX_LOG"\n'
                'echo "{line}"\n')
    # `uname -s` answers SANDBOX_UNAME (Linux): the second pass runs on Linux only
    STUB_UNAME = '#!/usr/bin/env bash\necho "${SANDBOX_UNAME:-Linux}"\n'
    STUB_LINE = "cerastes-vir-selftest: {cases} lowering cases written to $1, {rejections} rejection cases checked, 0 problems"

    @staticmethod
    def vir_floor(text):
        return int(re.search(r"^VIR_CASES_MIN=(\d+)$", text, re.M).group(1))

    @staticmethod
    def vir_rejection_floor(text):
        return int(re.search(r"^VIR_REJECTIONS_MIN=(\d+)$", text, re.M).group(1))

    def run_check(self, text, part=None, long_tier=None, base=None, extra=None, vir_line=None):
        """Run check.sh (the text given) in a sandbox; (exit status, stdout, the commands it ran, in order).  `vir_line` is what the
        stub VIR self-test prints (by default a line that states 3 cases and 3 rejection cases more than check.sh's floors)."""
        with tempfile.TemporaryDirectory() as d:
            t = Path(d)
            (t / "scripts").mkdir()
            (t / "bin").mkdir()
            (t / "build").mkdir()
            (t / "scripts" / "check.sh").write_text(text, encoding="utf-8")
            for sh in (HERE).glob("*.sh"):
                if sh.name != "check.sh":
                    (t / "scripts" / sh.name).write_text(self.STUB_SH, encoding="utf-8")
                    (t / "scripts" / sh.name).chmod(0o755)
            (t / "bin" / "python3").write_text(self.STUB_PYTHON.format(python=sys.executable), encoding="utf-8")
            (t / "bin" / "shellcheck").write_text(self.STUB_SH, encoding="utf-8")
            (t / "bin" / "uname").write_text(self.STUB_UNAME, encoding="utf-8")
            (t / "bin" / "uname").chmod(0o755)
            (t / "build" / "cerastes-vir-selftest").write_text(
                self.STUB_VIR.format(line=vir_line if vir_line is not None else self.STUB_LINE.format(
                    cases=self.vir_floor(text) + 3, rejections=self.vir_rejection_floor(text) + 3)), encoding="utf-8")
            for f in ((t / "bin" / "python3"), (t / "bin" / "shellcheck"), (t / "build" / "cerastes-vir-selftest"),
                      (t / "scripts" / "check.sh")):
                f.chmod(0o755)
            log = t / "log.txt"
            env = {"PATH": f"{t / 'bin'}:{os.environ.get('PATH', '/usr/bin:/bin')}", "HOME": str(t), "SANDBOX_LOG": str(log),
                   "REAL_SCRIPTS": str(HERE)}
            for key, value in (("CERASTES_CHECK_PART", part), ("CERASTES_LONG", long_tier), ("CERASTES_CHECK_BASE", base)):
                if value is not None:
                    env[key] = value
            env.update(extra or {})
            proc = subprocess.run(["bash", str(t / "scripts" / "check.sh")], cwd=t, env=env, capture_output=True, text=True,
                                  timeout=300)
            commands = log.read_text(encoding="utf-8").splitlines() if log.exists() else []
            return proc.returncode, proc.stdout + proc.stderr, commands

    @classmethod
    def setUpClass(cls):
        cls.text = CHECK_SH.read_text(encoding="utf-8")
        cls.default = cls.run_check(cls, cls.text)
        cls.parts = {part: cls.run_check(cls, cls.text, part=part, long_tier="1" if part == "long" else None)
                     for part in ("static", "tests-1-of-3", "tests-2-of-3", "tests-3-of-3", "long", "libcxx")}
        # the parts in the PR tier (question 656): the same parts of the same script, CERASTES_CHECK_BASE set
        cls.pr_default = cls.run_check(cls, cls.text, base="origin/main")
        cls.pr_parts = {part: cls.run_check(cls, cls.text, part=part, base="origin/main")
                        for part in ("static", "tests-1-of-3", "tests-2-of-3", "tests-3-of-3", "libcxx")}

    # The default run (CERASTES_CHECK_PART, CERASTES_CHECK_BASE and CERASTES_LONG unset): every command check.sh runs, in order,
    # as the stubs log them.  {shellcheck} is the scripts/*.sh of the sandbox (the real names), {cases} the VIR case count.
    # ` [E2E=1]` is CERASTES_REQUIRE_E2E=1 in the command's environment: exported by the harness self-test stage (every
    # command from the first self-test on has it, none before), so a gate on that export, or on a command's environment,
    # changes the list.
    DEFAULT_COMMANDS = (
        "python3 scripts/edg_tree.py check",
        "python3 scripts/vlibc_tree.py check",
        "scripts/bootstrap.sh --build-only",
        "bin/shellcheck {shellcheck}",
        "scripts/format.sh --check",
        "python3 -m py_compile scripts/*.py",
        "python3 scripts/check_paths.py",
        "python3 scripts/config_macros_table.py --check",
        "python3 scripts/run_tests.py --check-headers",
        "python3 scripts/check_doc_examples.py",
        "python3 scripts/vlibc_tree.py resolve",
        "python3 scripts/vlibc_contracts.py check --include-dir y/include/vlibc --list tests/vlibc/trusted_contracts.txt",
        "python3 scripts/mutate.py --validate",
        "python3 scripts/check_parts.py verify",
        "scripts/check_edg_config.sh",
        "scripts/check_edg_options.sh",
        "scripts/check_vlibc_headers.sh",
        "python3 scripts/shim_fingerprint.py --all",
        "python3 scripts/stdlib_macros.py",
        "python3 scripts/stdlib_values.py",
        "python3 scripts/run_selftests.py [E2E=1]",
        "python3 scripts/run_tests.py --pr-base={base} [E2E=1]",
        "python3 scripts/run_tests.py --stdlib=libc++ --pr-base={base} [E2E=1]",
        "python3 scripts/lint_viper.py [E2E=1]",
        "build/cerastes-vir-selftest build/vir-selftest [E2E=1]",
        "python3 scripts/run_tests.py --pr-base={base} --expect-passed {cases} build/vir-selftest [E2E=1]",
        "python3 scripts/lint_viper.py build/vir-selftest/*.vpr [E2E=1]",
        "python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table [CORPUS=build/vpr:build/vir-selftest] [E2E=1]",
        "python3 scripts/walker_oracle.py [E2E=1]",
        "python3 scripts/run_contracts.py [E2E=1]",
        "scripts/build_docs.sh [E2E=1]",
        "python3 scripts/check_doc_examples.py --html build/doc [E2E=1]",
        "python3 scripts/edg_tree.py describe --verify-build [E2E=1]",
        "python3 scripts/vlibc_tree.py describe [E2E=1]",
    )

    def default_commands(self, base=""):
        """DEFAULT_COMMANDS with its placeholders filled; in the PR tier (`base` is the commit) the token table does not run."""
        shellcheck = " ".join(f"scripts/{p.name}" for p in sorted(HERE.glob("*.sh")))
        commands = [c.format(shellcheck=shellcheck, base=base, cases=self.vir_floor(self.text) + 3) for c in self.DEFAULT_COMMANDS]
        return [c for c in commands if not (base and "CORPUS" in c)]

    @staticmethod
    def commands_of(run, environment=False):
        # what the stages ran: the questions the script asks check_parts.py about itself are no stage.  Each command carries
        # the variable the harness self-test stage exports (` [E2E=1]`) when it ran with it set; `environment` keeps that
        # mark, and otherwise it is taken off, so that runs that differ in it (the parts that skip the stage) compare
        commands = [c for c in run[2] if not c.startswith(("python3 scripts/check_parts.py runs ", "python3 scripts/check_parts.py validate "))]
        return commands if environment else [re.sub(r" \[E2E=1\]$", "", c) for c in commands]

    def test_both_vir_counts_have_a_floor_in_every_part(self):
        # the cases are generated in every part, so every part checks both numbers, before it runs a case; a line of another
        # form states no number
        cases, rejections = self.vir_floor(self.text), self.vir_rejection_floor(self.text)
        line = self.STUB_LINE.format
        good = line(cases=cases, rejections=rejections)
        red = (
            ("one case short", line(cases=cases - 1, rejections=rejections), "cases"),
            ("one rejection case short", line(cases=cases, rejections=rejections - 1), "rejection cases"),
            ("no rejection count", f"cerastes-vir-selftest: {cases} lowering cases written to $1, 0 problems", "rejection cases"),
            ("another word", good.replace("rejection cases checked", "rejections checked"), "rejection cases"),
            # bash reads it as octal, fails on the 9 and takes the failed comparison for "not below the floor"
            ("a leading zero", line(cases=cases, rejections="09999"), "rejection cases"),
            ("the count on a line of another tool",
             f"cerastes-vir-selftest: {cases} lowering cases written to $1, 0 problems\nother: x, {rejections} rejection cases checked, "
             "0 problems", "rejection cases"),
            ("a problem", good.replace("0 problems", "1 problems"), "cases"),
            ("the text checks skipped", good + "; THE TEXT CHECKS WERE SKIPPED", "cases"),
            ("two lines", good + "\n" + good, "cases"),
        )
        for part in (None, "static", "tests-1-of-3", "tests-2-of-3", "tests-3-of-3", "long"):
            long_tier = "1" if part == "long" else None
            with self.subTest(part=part, what="at the floors"):
                status, out, _ = self.run_check(self.text, part=part, long_tier=long_tier, vir_line=good)
                self.assertEqual(status, 0, out)
            for what, stated, which in red:
                with self.subTest(part=part, what=what):
                    status, out, commands = self.run_check(self.text, part=part, long_tier=long_tier, vir_line=stated)
                    self.assertNotEqual(status, 0, out)
                    self.assertNotIn("green", out)
                    self.assertRegex(out, rf"(?m)^check\.sh: the VIR self-test stated (no number of|[0-9\n]+) {which}; at least ")
                    self.assertEqual([c for c in commands if re.search(r"run_tests\.py .*build/vir-selftest|check_parts\.py vir ", c)],
                                     [])

    def test_the_default_run_is_the_whole_check(self):
        status, out, _ = self.default
        self.assertEqual(status, 0, out)
        self.assertIn("check.sh: all green", out)
        self.assertIn("check.sh: long tier: skipped", out)
        self.assertNotRegex(out, r"check\.sh: part ", "the default run says nothing of parts")
        # the whole ordered list of commands, nothing gated, nothing added, nothing dropped, nothing moved: a change of
        # check.sh that changes it changes this list in the same commit
        self.assertEqual(self.commands_of(self.default, environment=True), self.default_commands())
        # the default run asks check_parts.py nothing but the partition self-check
        self.assertEqual([c for c in self.default[2] if c.startswith("python3 scripts/check_parts.py")],
                         ["python3 scripts/check_parts.py verify"])

    def test_the_default_run_in_the_pr_tier_is_not_a_part_run(self):
        status, out, commands = self.run_check(self.text, base="origin/main")
        self.assertEqual(status, 0, out)
        self.assertIn("check.sh: green in the PR tier", out)
        self.assertNotIn("CORPUS", "\n".join(commands))
        self.assertEqual(self.commands_of((status, out, commands), environment=True), self.default_commands("origin/main"))

    def test_the_stage_question_cannot_fail_open(self):
        # check_parts.py runs PART STAGE failing, in any way, between two stages: the part fails there, it never skips the
        # stage and goes on to a green line (a helper that is killed, crashes or says nothing is no "no")
        gated = (("static", ("lint", "edg configuration", "harness self-test", "token table", "walker oracle", "docs")),
                 ("tests-1-of-3", ("tests", "viper lint")))
        cases = [(part, stage, mode) for part, stages in gated for stage in stages for mode in ("1", "2")]
        cases += [("static", "lint", mode) for mode in ("kill", "crash", "empty", "garbage")]
        cases += [("tests-1-of-3", "tests", mode) for mode in ("kill", "crash", "empty", "garbage")]
        for part, stage, mode in cases:
            with self.subTest(part=part, stage=stage, mode=mode):
                status, out, commands = self.run_check(self.text, part=part, extra={"SANDBOX_RUNS_FAIL": f"{mode}:{stage}"})
                self.assertNotEqual(status, 0, out)
                self.assertNotIn("green", out)
                self.assertIn(f'check.sh: scripts/check_parts.py runs {part} "{stage}"', out)
                self.assertNotIn("python3 scripts/edg_tree.py describe --verify-build", commands)
        # the control: the same part with no fault in the helper is green
        self.assertEqual(self.run_check(self.text, part="static", extra={"SANDBOX_RUNS_FAIL": "1:no such stage"})[0], 0)

    def test_the_stage_question_cannot_fail_open_in_the_pr_tier(self):
        # the same faults of the helper with CERASTES_CHECK_BASE set (the stage question reads it): red, never a skipped stage
        gated = (("static", ("lint", "edg configuration", "harness self-test", "token table", "walker oracle", "docs")),
                 ("tests-1-of-3", ("tests", "viper lint")))
        cases = [(part, stage, mode) for part, stages in gated for stage in stages for mode in ("1", "2", "kill", "crash", "empty", "garbage")]
        for part, stage, mode in cases:
            with self.subTest(part=part, stage=stage, mode=mode):
                status, out, commands = self.run_check(self.text, part=part, base="origin/main",
                                                       extra={"SANDBOX_RUNS_FAIL": f"{mode}:{stage}"})
                self.assertNotEqual(status, 0, out)
                self.assertNotIn("green", out)
                self.assertIn(f'check.sh: scripts/check_parts.py runs {part} "{stage}"', out)
                self.assertNotIn("python3 scripts/edg_tree.py describe --verify-build", commands)
        self.assertEqual(self.run_check(self.text, part="static", base="origin/main",
                                        extra={"SANDBOX_RUNS_FAIL": "1:no such stage"})[0], 0)

    def test_the_stage_answer_is_yes_or_no_with_status_zero(self):
        import contextlib
        import io
        for part, stage, answer in (("static", "lint", "yes"), ("static", "tests", "no"), ("tests-2-of-8", "tests", "yes"),
                                    ("tests-2-of-8", "docs", "no"), ("long", "build", "yes")):
            out = io.StringIO()
            with self.subTest(part=part, stage=stage), contextlib.redirect_stdout(out):
                status = cp.main(["runs", part, stage])
            self.assertEqual((status, out.getvalue()), (0, answer + "\n"))
        err = io.StringIO()
        with contextlib.redirect_stdout(io.StringIO()) as out, contextlib.redirect_stderr(err):
            self.assertEqual(cp.main(["runs", "static", "no such stage"]), 2)
            self.assertEqual(cp.main(["runs", "tests-9-of-8", "lint"]), 2)
        self.assertEqual(out.getvalue(), "", "an error is no answer")

    def test_the_token_table_of_the_part_static_reads_the_corpus_of_the_default_run(self):
        # the default run's build/vpr has no tests/long (they are skipped without CERASTES_LONG); the regeneration writes them
        # too, and the part static leaves them out, so that the two corpora are the same
        status, out, commands = self.run_check(self.text, part="static", extra={"SANDBOX_LIST_CORPUS": "1"})
        self.assertEqual(status, 0, out)
        listing = [c for c in commands if c.startswith("corpus files: ")]
        self.assertEqual(listing, ["corpus files: build/vpr-regen/tests/memory/m.c.verify.vpr"])

    def test_a_part_ends_without_all_green(self):
        for part, run in self.parts.items():
            with self.subTest(part):
                status, out, _ = run
                self.assertEqual(status, 0, out)
                self.assertIn(f"check.sh: part {part} green (not the full check)", out)
                self.assertNotIn("in the PR tier", out, "the full check's parts say nothing of the tier")
                self.assertNotIn("all green", out)

    def test_the_parts_run_every_command_of_the_default_run_once(self):
        default = self.commands_of(self.default)
        runs = {part: self.commands_of(run) for part, run in self.parts.items()}
        # the commands that stand under every stage, and the reports
        every = [c for c in default if all(c in cmds for cmds in runs.values())]
        self.assertEqual(sorted(set(every)), sorted({
            "python3 scripts/edg_tree.py check", "python3 scripts/vlibc_tree.py check", "scripts/bootstrap.sh --build-only",
            "python3 scripts/edg_tree.py describe --verify-build", "python3 scripts/vlibc_tree.py describe",
            f"build/cerastes-vir-selftest build/vir-selftest"}))
        slices = [p for p in self.parts if p not in ("static", "libcxx")]
        # replaced by the part's own form
        replaced = {
            "python3 scripts/run_tests.py --pr-base=",
            "python3 scripts/run_tests.py --stdlib=libc++ --pr-base=",
            f"python3 scripts/run_tests.py --pr-base= --expect-passed {self.vir_floor(self.text) + 3} build/vir-selftest",
            "python3 scripts/lint_viper.py build/vir-selftest/*.vpr",
            "python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table [CORPUS=build/vpr:build/vir-selftest]",
        }
        for command in default:
            if command in every or command in replaced:
                continue
            owners = [p for p, cmds in runs.items() if command in cmds]
            with self.subTest(command):
                if command == "python3 scripts/lint_viper.py":
                    self.assertEqual(owners, slices)
                else:
                    self.assertEqual(owners, ["static"])
                for p in owners:
                    self.assertEqual(runs[p].count(command), 1)
        # and what a part does in place of them
        # the second pass, in the parts `long` and `libcxx` only, and each once
        self.assertEqual({p: [c for c in cmds if "second-pass" in c] for p, cmds in runs.items() if any("second-pass" in c for c in cmds)},
                         {p: [f"python3 scripts/check_parts.py second-pass {p}"] for p in ("long", "libcxx")})
        self.assertEqual([c for c in runs["libcxx"] if "run-tests" in c], [])
        for part in slices:
            self.assertIn(f"python3 scripts/check_parts.py run-tests {part}", runs[part])
        for part in slices:
            self.assertIn(f"python3 scripts/check_parts.py vir {part} build/vir-selftest {self.vir_floor(self.text) + 3}", runs[part])
        self.assertEqual([c for c in runs["static"] if "run-tests" in c or "check_parts.py vir" in c or "run_tests.py --pr-base" in c], [
            f"python3 scripts/check_parts.py vir static build/vir-selftest {self.vir_floor(self.text) + 3}"])
        self.assertIn("python3 scripts/regen_vpr.py --out build/vpr-regen", runs["static"])
        self.assertIn("python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table "
                      "[CORPUS=build/vpr-regen:build/vir-selftest]", runs["static"])
        for part in slices:
            self.assertFalse([c for c in runs[part] if "CORPUS" in c or "regen_vpr" in c], part)

    def test_a_part_in_the_pr_tier_ends_without_all_green(self):
        for part, run in self.pr_parts.items():
            with self.subTest(part):
                status, out, _ = run
                self.assertEqual(status, 0, out)
                self.assertIn("check.sh: the PR tier, against origin/main", out)
                # the last line names the tier (audit S1): a PR-tier part is never quoted as a part of the full check
                self.assertIn(f"check.sh: part {part} green in the PR tier (not the full check)", out)
                self.assertNotIn(f"check.sh: part {part} green (not the full check)", out)
                self.assertNotIn("all green", out)
                self.assertNotIn("check.sh: green in the PR tier", out, "that line is the unsplit tier's")

    def test_the_parts_in_the_pr_tier_run_every_command_of_the_unsplit_pr_tier_once(self):
        base = "origin/main"
        unsplit = self.commands_of(self.pr_default)
        self.assertEqual(self.pr_default[0], 0, self.pr_default[1])
        runs = {part: self.commands_of(run) for part, run in self.pr_parts.items()}
        every = [c for c in unsplit if all(c in cmds for cmds in runs.values())]
        self.assertEqual(sorted(set(every)), sorted({
            "python3 scripts/edg_tree.py check", "python3 scripts/vlibc_tree.py check", "scripts/bootstrap.sh --build-only",
            "python3 scripts/edg_tree.py describe --verify-build", "python3 scripts/vlibc_tree.py describe",
            "build/cerastes-vir-selftest build/vir-selftest"}))
        slices = [p for p in self.pr_parts if p not in ("static", "libcxx")]
        replaced = {
            f"python3 scripts/run_tests.py --pr-base={base}",
            f"python3 scripts/run_tests.py --stdlib=libc++ --pr-base={base}",
            f"python3 scripts/run_tests.py --pr-base={base} --expect-passed {self.vir_floor(self.text) + 3} build/vir-selftest",
            "python3 scripts/lint_viper.py build/vir-selftest/*.vpr",
        }
        for command in unsplit:
            if command in every or command in replaced:
                continue
            owners = [p for p, cmds in runs.items() if command in cmds]
            with self.subTest(command):
                self.assertEqual(owners, slices if command == "python3 scripts/lint_viper.py" else ["static"])
                for p in owners:
                    self.assertEqual(runs[p].count(command), 1)
        # and what a part does in place of the replaced ones: its own test run and VIR share; the token table in none
        for part in slices:
            self.assertEqual([c for c in runs[part] if "check_parts.py run-tests" in c], [f"python3 scripts/check_parts.py run-tests {part}"])
            self.assertIn(f"python3 scripts/check_parts.py vir {part} build/vir-selftest {self.vir_floor(self.text) + 3}", runs[part])
        self.assertEqual([c for c in runs["static"] if "run-tests" in c or "run_tests.py --pr-base" in c], [])
        for part, commands in runs.items():
            self.assertFalse([c for c in commands if "CORPUS" in c or "regen_vpr" in c or "test_viper_tokens.py AllowList" in c], part)
        # exactly the parts' stages of the full check but the token table
        full = {part: self.commands_of(run) for part, run in self.parts.items() if part != "long"}
        for part in runs:
            self.assertEqual([c for c in full[part] if "CORPUS" not in c and "regen_vpr" not in c], runs[part], part)

    def test_the_part_static_runs_no_test(self):
        commands = self.commands_of(self.parts["static"])
        self.assertFalse([c for c in commands if "run_tests.py --pr-base" in c or "check_parts.py run-tests" in c])
        self.assertIn("python3 scripts/check_parts.py verify", commands)
        self.assertIn("python3 scripts/run_tests.py --check-headers", commands)

    def test_the_part_static_runs_the_self_tests_with_the_front_end_required(self):
        # the self-tests that need the real front end must fail, not skip: the part static has the export the default run has
        commands = self.commands_of(self.parts["static"], environment=True)
        first = commands.index("python3 scripts/run_selftests.py [E2E=1]")
        self.assertEqual([c for c in commands[:first] if "[E2E=" in c], [])
        # one line runs the suites, all of them (decision 0016 item 16): no suite is run by a line of its own, the runner
        # gets no argument, and its table is the files on disk
        self.assertEqual([c for c in commands if "run_selftests" in c or re.search(r"scripts/test_\w+\.py(?! AllowList)", c)],
                         ["python3 scripts/run_selftests.py [E2E=1]"])
        self.assertEqual(sorted(rs.SUITES), sorted(p.stem for p in HERE.glob("test_*.py")))
        for part in ("tests-1-of-3", "long"):
            self.assertFalse([c for c in self.commands_of(self.parts[part], environment=True)
                              if "scripts/test_" in c or "run_selftests" in c], "a slice runs no self-test")

    def test_each_slice_is_its_own_slice(self):
        for k in (1, 2, 3):
            commands = self.commands_of(self.parts[f"tests-{k}-of-3"])
            self.assertEqual([c for c in commands if "check_parts.py run-tests" in c], [f"python3 scripts/check_parts.py run-tests tests-{k}-of-3"])

    def test_a_bad_part_stops_before_anything_runs(self):
        for part, long_tier, base in (("tests-9-of-8", None, None), ("everything", None, None), ("static", "1", None),
                                      ("long", "1", "origin/main"), ("long", None, "origin/main"), ("long", None, None),
                                      ("tests-1-of-4", "1", "origin/main")):
            with self.subTest(part=part, long_tier=long_tier, base=base):
                status, out, commands = self.run_check(self.text, part=part, long_tier=long_tier, base=base)
                self.assertNotEqual(status, 0, out)
                self.assertNotIn("python3 scripts/edg_tree.py check", commands)

    def test_an_empty_part_is_the_whole_check(self):
        status, out, commands = self.run_check(self.text, part="")
        self.assertEqual((status, commands), (self.default[0], self.default[2]), out)


class KeepGoingSandboxTests(unittest.TestCase):
    """check.sh with CERASTES_CHECK_KEEP_GOING (decision 0016, question 813), run on the stubbed tree of SandboxTests: a
    run that lets the check go on after a failed tests stage ends red, and never says green."""

    LOST = ("tests/a/one.c [c23]", "tests/a/one.c [c++20]", "tests/b/two.cpp [c++20]")
    REPORT = "--time-limit-report=build/check-time-limits.txt"
    ALONE = ("python3 scripts/run_tests.py -j 1 --vpr-dir build/check-alone/vpr tests/a/one.c tests/b/two.cpp")
    PARTS = (None, "tests-1-of-3", "long")

    @classmethod
    def setUpClass(cls):
        cls.text = CHECK_SH.read_text(encoding="utf-8")

    def check(self, tests_status=0, lost=(), alone_pass=(), alone_status=0, keep="1", part=None, base=None, extra=None,
              text=None, long_tier=None):
        extra = {"SANDBOX_TESTS_STATUS": str(tests_status), "SANDBOX_LOST": "\n".join(lost),
                 "SANDBOX_ALONE_PASS": "\n".join(alone_pass), "SANDBOX_ALONE_STATUS": str(alone_status), **(extra or {})}
        if keep is not None:
            extra["CERASTES_CHECK_KEEP_GOING"] = keep
        status, out, commands = SandboxTests.run_check(SandboxTests, self.text if text is None else text, part=part,
                                                       long_tier="1" if part == "long" else long_tier, base=base, extra=extra)
        return status, out, SandboxTests.commands_of((status, out, commands))

    def assert_not_green(self, out):
        self.assertNotIn("all green", out)
        self.assertNotIn("green in the PR tier (not the full check)", out)
        self.assertNotRegex(out, r"check\.sh: part \S+ green")

    def normal(self, part, base, long_tier=None):
        """The commands of the run without the variable (green)."""
        status, out, commands = self.check(keep=None, part=part, base=base, long_tier=long_tier)
        self.assertEqual(status, 0, out)
        return commands

    PASS_REPORT = "--time-limit-report=build/check-time-limits-libcxx.txt"
    PASS_LOST = ("tests/p/three.cpp [c++20, libc++]",)
    PASS_ALONE = "python3 scripts/run_tests.py -j 1 --stdlib=libc++ --vpr-dir build/check-alone/vpr tests/p/three.cpp"

    def with_report(self, commands):
        """The same, the test run given the report option and the second pass its own."""
        out = [c + " " + self.REPORT if c.startswith(("python3 scripts/check_parts.py run-tests ", "python3 scripts/run_tests.py --pr-base="))
               and "--expect-passed" not in c else
               c + " " + self.PASS_REPORT if c.startswith(("python3 scripts/check_parts.py second-pass ",
                                                           "python3 scripts/run_tests.py --stdlib=libc++ ")) else c for c in commands]
        self.assertNotEqual(out, commands)
        return out

    def pass_check(self, pass_status=75, tests_status=0, lost=(), pass_lost=None, part=None, base=None, keep="1",
                   alone_pass=(), alone_status=0, extra=None):
        """A check whose second pass ended with `pass_status`, having lost `pass_lost` to the time limit."""
        pass_lost = self.PASS_LOST if pass_lost is None else pass_lost
        return self.check(tests_status=tests_status, lost=lost, keep=keep, part=part, base=base, alone_pass=alone_pass,
                          alone_status=alone_status,
                          extra={"SANDBOX_PASS_STATUS": str(pass_status), "SANDBOX_PASS_LOST": "\n".join(pass_lost), **(extra or {})})

    def test_a_lost_run_of_the_second_pass_ends_red_and_is_run_again_on_its_library(self):
        for part, base in ((None, None), (None, "origin/main"), ("libcxx", None), ("libcxx", "origin/main"), ("long", None)):
            with self.subTest(part=part, base=base):
                status, out, commands = self.pass_check(part=part, base=base, alone_pass=self.PASS_LOST)
                self.assertEqual(status, 1, out)
                self.assert_not_green(out)
                self.assertEqual(commands, self.with_report(self.normal(part, base)) + [self.PASS_ALONE])
                self.assertIn("1 test run(s) lost to the Silicon time limit in the second pass (libc++)", out)
                self.assertRegex(out, r"(?m)^check\.sh: NOT green: .*: 1 test run\(s\) reached the Silicon time limit in the "
                                      r"second pass, 1 passed alone and 0 did not")

    def test_lost_runs_of_both_are_run_again_each_on_its_own_library(self):
        both = self.LOST + self.PASS_LOST
        for alone_status, passing, passed in ((0, both, 4), (1, self.LOST, 3)):
            with self.subTest(passed=passed):
                status, out, commands = self.pass_check(tests_status=75, lost=self.LOST, alone_pass=passing,
                                                        alone_status=alone_status)
                self.assertEqual(status, 1, out)
                self.assert_not_green(out)
                self.assertEqual(commands, self.with_report(self.normal(None, None)) + [self.ALONE, self.PASS_ALONE])
                self.assertIn(f"\ncheck.sh: NOT green: the check: 4 test run(s) reached the Silicon time limit in the tests stage "
                              f"and the second pass, {passed} passed alone and {4 - passed} did not; every later stage was green; "
                              f"the run alone ended with status {alone_status}\n", out)

    def test_a_second_pass_that_fails_ends_the_check_red(self):
        for part in (None, "libcxx", "long"):
            for keep, code, lost in ((None, 1, self.PASS_LOST), (None, 75, self.PASS_LOST), ("1", 1, self.PASS_LOST),
                                     ("1", 2, ()), ("1", 137, ())):
                with self.subTest(part=part, keep=keep, code=code):
                    status, out, commands = self.pass_check(pass_status=code, pass_lost=lost, keep=keep, part=part)
                    self.assertEqual(status, code, out)
                    self.assertNotIn("green", out)
                    self.assertFalse([c for c in commands if "lint_viper" in c or "describe" in c or " -j 1 " in c], commands)

    def test_a_75_of_the_second_pass_without_a_report_stops(self):
        status, out, commands = self.pass_check(pass_lost=(), extra={"SANDBOX_NO_REPORT": "1"})
        self.assertEqual(status, 1, out)
        self.assertNotIn("green", out)
        self.assertIn("the second pass ended with status 75", out)
        self.assertFalse([c for c in commands if "lint_viper" in c or " -j 1 " in c], commands)

    def test_the_second_pass_is_linux_only(self):
        # macOS reads libc++ already: its stage runs nothing, in the whole check and in the part `long`
        for part in (None, "long"):
            with self.subTest(part=part):
                status, out, commands = self.check(tests_status=0, keep=None, part=part, extra={"SANDBOX_UNAME": "Darwin"})
                self.assertEqual(status, 0, out)
                self.assertFalse([c for c in commands if "--stdlib" in c or "second-pass" in c], commands)
                self.assertTrue([c for c in self.check(tests_status=0, keep=None, part=part)[2]
                                 if "--stdlib" in c or "second-pass" in c])

    def scenarios(self):
        for part in (None, "tests-1-of-3"):
            for base in (None, "origin/main"):
                yield part, base
        yield "long", None

    def test_without_the_variable_a_75_is_an_ordinary_failure(self):
        for keep in (None, "0"):
            for part, base in self.scenarios():
                with self.subTest(keep=keep, part=part, base=base):
                    status, out, commands = self.check(tests_status=75, lost=self.LOST, keep=keep, part=part, base=base)
                    self.assertEqual(status, 75, out)  # the tests run's own status, as `set -e` gave it
                    self.assert_not_green(out)
                    self.assertNotIn("green", out)
                    self.assertFalse([c for c in commands if "time-limit" in c or " -j 1 " in c or "lint_viper" in c
                                      or "describe" in c], commands)
                    self.assertTrue(commands[-1].startswith(("python3 scripts/check_parts.py run-tests ",
                                                             "python3 scripts/run_tests.py --pr-base=")), commands[-1])

    def test_keep_going_with_a_green_tests_stage_is_the_default_check_plus_the_option(self):
        for part, base in self.scenarios():
            with self.subTest(part=part, base=base):
                status, out, commands = self.check(tests_status=0, part=part, base=base)
                self.assertEqual(status, 0, out)
                self.assertEqual(commands, self.with_report(self.normal(part, base)))
                last = ("check.sh: all green" if part is None and base is None else
                        "check.sh: green in the PR tier (not the full check)" if part is None else
                        f"check.sh: part {part} green")
                self.assertIn(last, out)
                self.assertNotIn("NOT green", out)

    def test_keep_going_after_lost_runs_runs_every_later_stage_then_the_lost_tests_and_ends_red(self):
        for part, base in self.scenarios():
            # every lost run may pass alone and the alone run still fail (another mode, a native compile): audit H2, D3
            for passing, passed, alone_status in (((), 0, 1), (self.LOST[:1], 1, 1), (self.LOST, 3, 0), (self.LOST, 3, 1),
                                                  (self.LOST, 3, 2)):
                with self.subTest(part=part, base=base, passed=passed):
                    status, out, commands = self.check(tests_status=75, lost=self.LOST, alone_pass=passing,
                                                       alone_status=alone_status, part=part, base=base)
                    self.assertEqual(status, 1, out)  # red even when every lost run passes alone
                    self.assert_not_green(out)
                    # every later command of the green run, in order, and the lost tests alone last
                    self.assertEqual(commands, self.with_report(self.normal(part, base)) + [self.ALONE])
                    scope = "the check" if part is None else f"part {part}"
                    if base:
                        scope += " in the PR tier"
                    line = (f"check.sh: NOT green: {scope}: 3 test run(s) reached the Silicon time limit in the tests "
                            f"stage, {passed} passed alone and {3 - passed} did not; every later stage was green; "
                            f"the run alone ended with status {alone_status}")
                    self.assertIn("\n" + line + "\n", out)
                    self.assertIn("check.sh: 3 test run(s) lost to the Silicon time limit in the tests stage; the later "
                                  "stages run all the same, and the check will end red\n", out)
                    after = out.split(line + "\n", 1)[1].splitlines()
                    long_line = ("check.sh: long tier: ran (CERASTES_LONG=1)" if part == "long" else
                                 "check.sh: long tier: skipped (set CERASTES_LONG=1 to run tests/long)")
                    self.assertEqual(after, [long_line] if part is None else [])

    def test_the_whole_check_with_the_long_tier(self):
        # audit H2, D1: the run a session ends with
        normal = self.normal(None, None, long_tier="1")
        self.assertIn("--long", "\n".join(normal))
        ran = "check.sh: long tier: ran (CERASTES_LONG=1)"
        status, out, commands = self.check(tests_status=0, long_tier="1")
        self.assertEqual(status, 0, out)
        self.assertEqual(commands, self.with_report(normal))
        self.assertIn("check.sh: all green\n" + ran + "\n", out)
        status, out, commands = self.check(tests_status=75, lost=self.LOST, alone_pass=self.LOST, long_tier="1")
        self.assertEqual(status, 1, out)
        self.assert_not_green(out)
        self.assertEqual(commands, self.with_report(normal) + [self.ALONE])
        self.assertIn("check.sh: NOT green: the check: 3 test run(s)", out)
        self.assertEqual(out.splitlines()[-1], ran)
        status, out, _ = self.check(tests_status=75, lost=self.LOST, keep=None, long_tier="1")
        self.assertEqual(status, 75, out)
        self.assertNotIn("green", out)
        # an end block that is skipped in this run only ends it green (the static guard refuses it too)
        skipped = self.text.replace("if (( tests_status != 0 )); then\n  step",
                                    "if (( tests_status != 0 )) && [[ \"$long_tier\" != 1 ]]; then\n  step")
        self.assertNotEqual(skipped, self.text)
        status, out, _ = self.check(tests_status=75, lost=self.LOST, long_tier="1", text=skipped)
        self.assertEqual(status, 0, out)
        self.assertIn("check.sh: all green\n", out)

    def test_a_report_lost_before_the_end_runs_nothing_alone(self):
        # audit H2, D-N3: run_tests.py with no path would run the whole tree
        for part, base in ((None, None), ("tests-1-of-3", None)):
            for how in ("remove", "empty", "blank"):
                with self.subTest(part=part, how=how):
                    status, out, commands = self.check(tests_status=75, lost=self.LOST, part=part, base=base,
                                                       extra={"SANDBOX_LOSE_REPORT": how})
                    self.assertEqual(status, 1, out)
                    self.assert_not_green(out)
                    self.assertEqual(commands, self.with_report(self.normal(part, base)))
                    scope = "the check" if part is None else f"part {part}"
                    self.assertIn(f"\ncheck.sh: NOT green: {scope}: 3 test run(s) reached the Silicon time limit in the "
                                  "tests stage, 0 passed alone and 3 did not; every later stage was green; nothing was run "
                                  "alone: build/check-time-limits.txt names no test\n", out)
        # without the guard the harness is started on no path
        unguarded = self.text.replace("(( ${#lost_tests[@]} + ${#pass_tests[@]} == 0 ))", "(( ${#lost_tests[@]} + ${#pass_tests[@]} == 999 ))")
        self.assertNotEqual(unguarded, self.text)
        unguarded = unguarded.replace("(( ${#lost_tests[@]} > 0 ))", "(( ${#lost_tests[@]} >= 0 ))")
        _, _, commands = self.check(tests_status=75, lost=self.LOST, text=unguarded, extra={"SANDBOX_LOSE_REPORT": "empty"})
        self.assertIn("python3 scripts/run_tests.py -j 1 --vpr-dir build/check-alone/vpr", commands)

    def test_keep_going_with_another_status_stops_at_the_tests_stage(self):
        for part, base in self.scenarios():
            for code in (1, 2, 74, 76, 130, 137):
                with self.subTest(part=part, base=base, code=code):
                    status, out, commands = self.check(tests_status=code, lost=self.LOST, part=part, base=base)
                    self.assertEqual(status, code, out)
                    self.assertNotIn("green", out)
                    self.assertFalse([c for c in commands if "lint_viper" in c or "describe" in c or " -j 1 " in c], commands)

    def test_a_75_without_a_report_stops(self):
        for extra in ({"SANDBOX_NO_REPORT": "1"}, None):  # no file at all, and an empty one
            with self.subTest(extra=extra):
                status, out, commands = self.check(tests_status=75, lost=(), extra=extra)
                self.assertEqual(status, 1, out)
                self.assertNotIn("green", out)
                self.assertIn("is empty or missing", out)
                self.assertFalse([c for c in commands if "lint_viper" in c or " -j 1 " in c], commands)

    def test_a_later_stage_that_fails_after_lost_runs_stops_the_check(self):
        # viper lint, the run of the VIR cases, and (the whole check) the walker oracle and the docs' HTML check
        for part, commands_that_fail in ((None, ("scripts/lint_viper.py", "--expect-passed", "scripts/walker_oracle.py",
                                                 "check_doc_examples.py --html", "edg_tree.py describe")),
                                         ("tests-1-of-3", ("scripts/lint_viper.py", "check_parts.py vir ", "edg_tree.py describe"))):
            for fail in commands_that_fail:
                with self.subTest(part=part, fail=fail):
                    status, out, commands = self.check(tests_status=75, lost=self.LOST, part=part,
                                                       extra={"SANDBOX_FAIL_CMD": fail})
                    self.assertEqual(status, 1, out)
                    self.assert_not_green(out)
                    self.assertNotIn("NOT green", out, "it did not get to the end")
                    self.assertTrue(any(fail in c for c in commands), commands)
                    self.assertFalse([c for c in commands if " -j 1 " in c], commands)

    def test_the_part_static_runs_no_test_so_the_variable_changes_nothing(self):
        for base in (None, "origin/main"):
            with self.subTest(base=base):
                status, out, commands = self.check(tests_status=75, lost=self.LOST, part="static", base=base)
                self.assertEqual(status, 0, out)
                self.assertEqual(commands, self.normal("static", base))
                self.assertIn("check.sh: part static green", out)

    def test_values_of_the_variable(self):
        for value in ("", "2", "yes", "01", " 1"):
            with self.subTest(value=value):
                status, out, commands = self.check(keep=value)
                self.assertEqual(status, 1, out)
                self.assertIn("CERASTES_CHECK_KEEP_GOING=" + value + " is not 0 or 1", out)
                self.assertNotIn("python3 scripts/edg_tree.py check", commands)

    def signature(self, text):
        """What a keep-going check.sh does in the three cases that matter, plus the default run's 75."""
        out = []
        for code, keep in ((0, "1"), (75, "1"), (1, "1"), (75, None)):
            status, printed, commands = self.check(tests_status=code, lost=self.LOST, keep=keep, text=text)
            out.append((status, "all green" in printed, "NOT green:" in printed, any(" -j 1 " in c for c in commands),
                        any("lint_viper" in c for c in commands), any(self.REPORT in c for c in commands)))
        return out

    def end_pieces(self):
        """check.sh's end after lost tests, its part's end and its whole check's green lines: three adjacent pieces.  The
        end begins at the start of a line: `if (( tests_status != 0 )); then` also ends the tests stage's `elif`."""
        text = self.text
        start = text.index("\nif (( tests_status != 0 )); then") + 1
        part = text.index('if [[ -n "$part" ]]; then\n  # a part', start)
        green = text.index('if [[ -n "$pr_base" ]]; then\n  printf \'\\ncheck.sh: green', part)
        report = text.index('if [[ "$long_tier" == 1 ]]; then\n  printf', green)
        return text[start:part], text[part:green], text[green:report]

    def test_moving_or_removing_the_end_block_is_caught_for_its_own_reason(self):
        # audit H2, D2: only the end block is removed or moved; every stage still runs
        text = self.text
        lost, part_end, green = self.end_pieces()
        self.assertNotIn("lint_viper", lost)
        whole = lost + part_end + green
        mutants = {"removed": text.replace(lost, ""), "after": text.replace(whole, part_end + green + lost),
                   "swapped": text.replace(whole, green + part_end + lost)}
        self.assertEqual(len(set(mutants.values())), 3)
        part = "tests-1-of-3"
        part_line = f"check.sh: part {part} green (not the full check)"

        def seen(mutant, part=None):
            status, out, commands = self.check(tests_status=75, lost=self.LOST, part=part, text=mutant)
            self.assertTrue(any("lint_viper" in c for c in commands), "a later stage did not run")
            found = tuple(w for w in ("check.sh: all green", part_line, "check.sh: NOT green:") if w in out)
            return status, found, any(" -j 1 " in c for c in commands)

        all_green, not_green = "check.sh: all green", "check.sh: NOT green:"
        self.assertEqual(seen(text), (1, (not_green,), True))
        self.assertEqual(seen(text, part), (1, (not_green,), True))
        # gone: a green end after lost runs, and nothing is run alone
        self.assertEqual(seen(mutants["removed"]), (0, (all_green,), False))
        self.assertEqual(seen(mutants["removed"], part), (0, (part_line,), False))
        # after the green lines: the whole check says green before it says NOT green; a part leaves green before the end
        self.assertEqual(seen(mutants["after"]), (1, (all_green, not_green), True))
        self.assertEqual(seen(mutants["after"], part), (0, (part_line,), False))
        # swapped with the whole check's green lines: they stand before the part's end, so a part says `all green` too
        self.assertEqual(seen(mutants["swapped"]), (1, (all_green, not_green), True))
        self.assertEqual(seen(mutants["swapped"], part), (0, (all_green, part_line), False))

    # audit H2, D-N1: every configuration of the check, as (part, CERASTES_LONG, CERASTES_CHECK_BASE)
    CONFIGS = ((None, None, None), (None, "1", None), (None, None, "origin/main"), ("static", None, None),
               ("tests-1-of-3", None, None), ("tests-1-of-3", None, "origin/main"), ("long", "1", None), ("libcxx", None, None))

    def swallowed(self, text, only=None):
        """Every python3 command of every configuration made to fail in turn (`only`: these commands), in the default mode
        and in a keep-going run after a 75.  Returns the number of runs and what is wrong: a run that ends 0, that prints a
        green line, or that goes on to say every later stage was green."""
        lost_run = {"CERASTES_CHECK_KEEP_GOING": "1", "SANDBOX_TESTS_STATUS": "75", "SANDBOX_LOST": "\n".join(self.LOST),
                    "SANDBOX_ALONE_PASS": "\n".join(self.LOST)}
        green = re.compile(r"all green|green in the PR tier \(not|check\.sh: part \S+ green")

        def run(part, long_tier, base, extra):
            return SandboxTests.run_check(SandboxTests, text, part=part, long_tier=long_tier, base=base, extra=extra)

        jobs = []
        for mode in ({}, lost_run):
            for part, long_tier, base in self.CONFIGS:
                commands = run(part, long_tier, base, mode)[2]
                lines = dict.fromkeys(re.sub(r"( \[(CORPUS|E2E)=[^\]]*\])+$", "", c) for c in commands
                                      if c.startswith("python3 "))
                jobs += [(part, long_tier, base, mode, c) for c in lines if only is None or c in only]

        def one(job):
            part, long_tier, base, mode, command = job
            status, out, commands = run(part, long_tier, base, {**mode, "SANDBOX_FAIL_LINE": command})
            wrong = []
            if not any(c.startswith(command) for c in commands):
                wrong.append("the command did not run")
            if status == 0:
                wrong.append("ended with status 0")
            if green.search(out):
                wrong.append("printed a green line")
            if mode and "NOT green:" in out and " -j 1 " not in command:
                wrong.append("went on to the end")
            return [(part, long_tier, base, "after a 75" if mode else "default", command, w) for w in wrong]

        with concurrent.futures.ThreadPoolExecutor(max_workers=min(8, os.cpu_count() or 1)) as pool:
            return len(jobs), [f for found in pool.map(one, jobs) for f in found]

    def test_each_python_command_that_fails_ends_the_check_red(self):
        runs, wrong = self.swallowed(self.text)
        self.assertEqual(wrong, [])
        self.assertGreater(runs, 200, "the loop covered every configuration")

    def test_a_swallowed_failure_is_found_by_the_failing_commands(self):
        text = self.text
        walker = "python3 scripts/walker_oracle.py"
        contracts = "python3 scripts/run_contracts.py"
        at_lint = 'step "viper lint"\n'
        mutants = {
            "a red stage swallowed": (contracts, text.replace("  " + contracts + "\n", f"  if {contracts}; then :; fi\n")),
            "a python3 function": (walker, text.replace(
                at_lint, 'python3() { if command python3 "$@"; then :; fi; }\n' + at_lint)),
            "errexit switched off": (walker, text.replace(at_lint, "set +o errexit\n" + at_lint)),
        }
        for what, (command, mutant) in mutants.items():
            with self.subTest(what):
                self.assertNotEqual(mutant, text, "mutation did not apply")
                runs, wrong = self.swallowed(mutant, only=(command,))
                self.assertGreater(runs, 0)
                for mode in ("default", "after a 75"):
                    self.assertTrue([w for w in wrong if w[3] == mode], (mode, wrong))

    def test_mutants_of_check_sh_behave_differently(self):
        text = self.text
        lost, part_end, green = self.end_pieces()
        whole = lost + part_end + green
        mutants = {
            "the status compared with another number": text.replace("(( tests_status == 75 ))", "(( tests_status == 74 ))"),
            "the exit at the end removed": text.replace("  fi\n  exit 1\nfi\n", "  fi\nfi\n"),
            "the NOT green branch swapped with the green one": text.replace(whole, green + part_end + lost),
            "the end removed": text.replace(lost, ""),
            "the end after the green lines": text.replace(whole, part_end + green + lost),
            "the variable's test inverted": text.replace('if [[ "$keep_going" == 1 ]]; then', 'if [[ "$keep_going" != 1 ]]; then'),
            "the report option dropped": text.replace('${long_flag:+"$long_flag"} ${keep_going_flag:+"$keep_going_flag"}',
                                                      '${long_flag:+"$long_flag"}'),
            "the tests' status forgotten": text.replace('step "viper lint"\n', 'tests_status=0\nstep "viper lint"\n'),
        }
        real = self.signature(text)
        self.assertEqual([row[:4] for row in real], [(0, True, False, False), (1, False, True, True), (1, False, False, False),
                                                     (75, False, False, False)])
        for what, mutant in mutants.items():
            with self.subTest(what):
                self.assertNotEqual(mutant, text, "mutation did not apply")
                self.assertNotEqual(self.signature(mutant), real, what)

    SCALE_LINE = ("check.sh: time scale 4 (CERASTES_TIME_SCALE): every time limit of the harness was multiplied by it")

    def test_every_final_line_is_followed_by_the_time_scale_when_it_is_set(self):
        # audit H1, A2: a check whose limits were multiplied never ends without saying so
        for part, base in self.scenarios():
            for tests_status, keep in ((0, None), (0, "1"), (75, "1")):
                for value in (None, "", "4"):
                    with self.subTest(part=part, base=base, status=tests_status, keep=keep, value=value):
                        extra = {} if value is None else {"CERASTES_TIME_SCALE": value}
                        status, out, _ = self.check(tests_status=tests_status, lost=self.LOST, keep=keep, part=part,
                                                    base=base, extra=extra)
                        self.assertEqual(status, 1 if tests_status else 0, out)
                        lines = out.splitlines()
                        final = [i for i, l in enumerate(lines) if re.match(
                            r"check\.sh: (all green|green in the PR tier|part \S+ green|NOT green:)", l)]
                        self.assertEqual(len(final), 1, out)
                        after = lines[final[0] + 1:]
                        long_line = [l for l in after if l.startswith("check.sh: long tier: ")]
                        self.assertEqual(len(long_line), 1 if part is None else 0, out)
                        if value == "4":
                            self.assertEqual(after, [self.SCALE_LINE, *long_line], out)
                        else:
                            self.assertEqual(after, long_line, out)
                            self.assertNotIn("time scale", out)

    def test_the_report_option_is_passed_on_to_the_harness(self):
        calls = []
        with mock.patch.object(rt, "main", lambda argv: calls.append(argv) or 75), mock.patch.object(rt, "install_stop_handlers"), \
                mock.patch.object(cp, "universe", lambda root=ROOT: [("tests/a/x.c", False)]), \
                mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": ""}):
            part = next(f"tests-{k}-of-3" for k in range(1, 4) if cp.slice_of("tests/a/x.c", 3) == k)
            self.assertEqual(cp.main(["run-tests", part, self.REPORT]), 75)
            self.assertEqual(calls, [[self.REPORT, str(ROOT / "tests/a/x.c")]])
            calls.clear()
            for bad in ("--long", "--time-limit-report=", "--time-limit-report", "tests/a/x.c"):
                with self.subTest(bad=bad), mock.patch("sys.stderr"):
                    self.assertEqual(cp.main(["run-tests", part, bad]), 2)
            with mock.patch("sys.stderr"):
                self.assertEqual(cp.main(["run-tests", part, self.REPORT, "--long"]), 2)
            self.assertEqual(calls, [])


class CiPartsTests(unittest.TestCase):
    def test_the_table_of_the_toolchains_file(self):
        good = {"macos": 8, "linux": 8, "long": False, "pr_macos": 4, "pr_linux": 4}
        self.assertEqual(ci_profile.parts_problems(good), [])
        for table in ({}, {"macos": 8, "linux": 8}, {"macos": 8, "linux": 8, "long": False},
                      {k: v for k, v in good.items() if k != "pr_linux"}, dict(good, pr_macos=0), dict(good, pr_linux=65),
                      dict(good, pr_macos="4"), dict(good, pr_linux=True), dict(good, pr_linux=False),
                      dict(good, macos=0), dict(good, linux=65), dict(good, macos="8"), dict(good, macos=True),
                      dict(good, long=0), dict(good, windows=2), [], "x"):
            with self.subTest(table):
                self.assertTrue(ci_profile.parts_problems(table))
        data = {"schema": 1, "profile": [dict(p) for p in ci_profile.load().values()], "parts": {"macos": 8}}
        self.assertTrue(ci_profile.problems_of(data, ROOT))
        data["parts"] = dict(good)
        self.assertEqual(ci_profile.problems_of(data, ROOT), [])
        import tomllib
        table = tomllib.loads((HERE / "ci_toolchains.toml").read_text(encoding="utf-8"))["parts"]
        self.assertEqual(ci_profile.load_parts(), {platform: ci_profile.part_names(table[platform], table["long"],
                                                                                    platform == "linux")
                                                   for platform in ("macos", "linux")})
        # the PR tier has its own counts and never the long tier
        self.assertEqual(ci_profile.load_parts(tier="pr"), {platform: ci_profile.part_names(table[f"pr_{platform}"],
                                                                                            libcxx=platform == "linux")
                                                            for platform in ("macos", "linux")})
        # decision 1702: twelve parts of the full check; question 656: four parts of the PR tier, six on Linux (question
        # 1712: a Linux part of a large merge push reached the six hours)
        self.assertEqual((table["macos"], table["linux"]), (12, 12))
        self.assertEqual((table["pr_macos"], table["pr_linux"]), (4, 6))
        self.assertEqual(ci_profile.parts_of(table, "pr")["macos"], ["static", *(f"tests-{k}-of-4" for k in range(1, 5))])
        self.assertEqual(ci_profile.parts_of(table, "pr")["linux"],
                         ["static", *(f"tests-{k}-of-6" for k in range(1, 7)), "libcxx"])
        with self.assertRaises(ci_profile.ProfileError):
            ci_profile.parts_of(table, "nightly")

    def test_the_names_are_check_parts_names(self):
        for slices in (1, 2, 8, 64):
            for long, libcxx in ((l, c) for l in (False, True) for c in (False, True)):
                names = ci_profile.part_names(slices, long, libcxx)
                self.assertEqual(len(names), 1 + slices + long + libcxx)
                self.assertEqual(len(set(names)), len(names))
                self.assertEqual(names[0], "static")
                kinds = [cp.parse(n) for n in names]
                self.assertEqual([k for k in kinds if k[0] == "tests"], [("tests", i, slices) for i in range(1, slices + 1)])
                self.assertEqual(sum(1 for k in kinds if k[0] == "long"), int(long))
                self.assertEqual(sum(1 for k in kinds if k[0] == "libcxx"), int(libcxx))
        self.assertEqual(ci_profile.parts_of({}), {})

    def test_the_parts_ci_runs_are_the_parts_check_parts_accepts_on_that_platform(self):
        # record 0083 item 9: a kind of part that check_parts.py knows and CI never runs is a test that nobody runs (without
        # `libcxx` Linux CI would lose libc++ at the switch and nothing would turn red), and a CI part that it refuses is a
        # red job.  The kinds are check_parts.PART_KINDS, the list behind the parts' names.
        table = {"macos": 3, "linux": 3, "long": True, "pr_macos": 2, "pr_linux": 2}
        for platform, host in (("macos", "darwin"), ("linux", "linux")):
            for tier, base in (("full", ""), ("pr", "origin/main")):
                with self.subTest(platform=platform, tier=tier):
                    names = ci_profile.parts_of(table, tier)[platform]
                    accepted = set()
                    for kind in cp.PART_KINDS:
                        name = kind if kind != "tests" else "tests-1-of-3"
                        env = {"CERASTES_CHECK_BASE": base, **({"CERASTES_LONG": "1"} if kind == "long" else {})}
                        try:
                            cp.validate(name, env, host)
                        except cp.PartError:
                            continue
                        accepted.add(kind)
                    self.assertEqual({cp.parse(n)[0] for n in names}, accepted)
                    # and every stage that runs on this platform is run by one of them
                    env = {"CERASTES_CHECK_BASE": base}
                    unrun = [stage for stage in cp.STAGES if not any(cp.runs(n, stage, env) for n in names)
                             and not (platform == "macos" and stage == "second pass")]  # check.sh runs it on Linux only
                    self.assertEqual(unrun, [cp.PR_TIER_SKIPS] if base else [])

    def test_the_schedule_and_a_dispatch_run_every_part_of_every_profile(self):
        profiles = ci_profile.load()
        parts = ci_profile.load_parts()
        self.assertTrue(parts)
        for event, day in [("schedule", d) for d in (1, 2, 3, 4)] + [("workflow_dispatch", None)]:
            names = ci_profile.select(profiles, event, "all" if event == "workflow_dispatch" else "", day)
            got = ci_profile.matrices(profiles, names, parts)
            for platform in ("macos", "linux"):
                for name in (n for n in names if profiles[n]["platform"] == platform):
                    entries = [e for e in got[platform] if e["profile"] == name]
                    with self.subTest(event=event, day=day, profile=name):
                        self.assertEqual([e["part"] for e in entries], parts[platform])
                        for e in entries:
                            cp.parse(e["part"])
                        self.assertEqual({e["profile"] for e in entries}, {name})
            labels = [e.get("label", e["profile"]) for entries in got.values() for e in entries]
            self.assertEqual(len(labels), len(set(labels)), "a label (the job's name and its artifact's) is used twice")
            self.assertEqual([e for e in got["windows"] if "part" in e], [], "the Windows job is not split (decision 0072)")

    def test_the_tier_of_an_event(self):
        self.assertEqual({e: ci_profile.tier_of(e) for e in ("push", "pull_request", "schedule", "workflow_dispatch")},
                         {"push": "pr", "pull_request": "pr", "schedule": "full", "workflow_dispatch": "full"})

    def test_the_pr_tier_is_split_in_the_pr_parts(self):
        # question 656: a push or pull request runs static and tests-K-of-N (N = pr_macos, pr_linux) of the two references,
        # never `long`, and Windows in one job
        profiles = ci_profile.load()
        parts = ci_profile.load_parts(tier="pr")
        for event in ("pull_request", "push"):
            names = ci_profile.select(profiles, event)
            got = ci_profile.matrices(profiles, names, parts)
            self.assertEqual([n for n in names if profiles[n]["platform"] != "windows"], ["macos-27", "ubuntu-26.04"])
            for platform, name, n in (("macos", "macos-27", 4), ("linux", "ubuntu-26.04", 6)):
                entries = got[platform]
                self.assertEqual([e["part"] for e in entries], ["static", *(f"tests-{k}-of-{n}" for k in range(1, n + 1)),
                                                               *(["libcxx"] if platform == "linux" else [])])
                self.assertEqual([e["label"] for e in entries], [f"{name}-{e['part']}" for e in entries])
                self.assertEqual({(e["profile"], e["runner"], e["jobs"]) for e in entries},
                                 {(name, profiles[name]["runner"], profiles[name]["jobs"])})
                for e in entries:
                    self.assertNotEqual(e["part"], "long")
                    cp.parse(e["part"])
            self.assertEqual([e for e in got["windows"] if "part" in e], [], "the Windows job is not split (decision 0072)")
            self.assertEqual(len(got["windows"]), 1)
            labels = [e.get("label", e["profile"]) for entries in got.values() for e in entries]
            self.assertEqual(len(labels), len(set(labels)))
            self.assertEqual(len(labels), 14, "a push or pull request is fourteen check jobs")

    def test_the_matrix_command_per_event(self):
        # the command the workflow runs (ci_profile.py matrix --event E): the PR tier's entries carry parts, the full check's its own
        def entries(event, *extra):
            out = subprocess.run([sys.executable, "-I", str(HERE / "ci_profile.py"), "matrix", "--event", event, *extra],
                                 capture_output=True, text=True, check=True).stdout
            import json
            return {line.split("=", 1)[0]: json.loads(line.split("=", 1)[1]) for line in out.splitlines()}
        pr_linux = ["static", *(f"tests-{k}-of-6" for k in range(1, 7)), "libcxx"]
        for event in ("push", "pull_request"):
            got = entries(event)
            self.assertEqual([e["part"] for e in got["macos"]], ["static", "tests-1-of-4", "tests-2-of-4", "tests-3-of-4", "tests-4-of-4"])
            self.assertEqual([e["part"] for e in got["linux"]], pr_linux)
        for event in ("schedule", "workflow_dispatch"):
            got = entries(event)
            full = {"static", *(f"tests-{k}-of-12" for k in range(1, 13))}
            self.assertEqual({e["part"] for e in got["macos"]}, full)
            self.assertEqual({e["part"] for e in got["linux"]}, full | {"libcxx"})
        # and the `parts` command, with the event
        def parts(*args):
            return subprocess.run([sys.executable, "-I", str(HERE / "ci_profile.py"), "parts", *args], capture_output=True,
                                  text=True, check=True).stdout.split()
        self.assertEqual(parts("linux", "--event", "push"), pr_linux)
        self.assertEqual(parts("macos", "--event", "push"), ["static", "tests-1-of-4", "tests-2-of-4", "tests-3-of-4", "tests-4-of-4"])
        self.assertEqual(len(parts("linux")), 14)
        self.assertEqual(len(parts("macos")), 13)
        self.assertEqual(parts("linux", "--event", "schedule"), parts("linux"))
        self.assertEqual(parts("windows", "--event", "push"), [])
        # an event the matrix refuses is refused, not read as the full check (audit S3)
        for event in ("pul_request", "merge_group", "pull_request_target", "foo", ""):
            with self.subTest(event=event):
                proc = subprocess.run([sys.executable, "-I", str(HERE / "ci_profile.py"), "parts", "linux", "--event", event],
                                      capture_output=True, text=True)
                self.assertEqual((proc.returncode, proc.stdout), (1, ""), proc.stderr)
                self.assertIn("no selection for the event", proc.stderr)
                matrix = subprocess.run([sys.executable, "-I", str(HERE / "ci_profile.py"), "matrix", "--event", event],
                                        capture_output=True, text=True)
                self.assertEqual(matrix.returncode, 1)

    def test_the_parts_of_a_platform_cover_every_stage_and_every_test(self):
        # the part names a job runs are a set that runs every stage once (static) and every test file once; in the PR tier
        # every stage of the unsplit tier (all but the token table) and no long test
        tests = synthetic_tests(2000)
        for tier, environ in (("full", {}), ("pr", {"CERASTES_CHECK_BASE": "origin/main"})):
            for platform, names in ci_profile.load_parts(tier=tier).items():
                with self.subTest(tier=tier, platform=platform):
                    for stage, who in cp.STAGES.items():
                        runners = [p for p in names if cp.runs(p, stage, environ)]
                        if who == "second":
                            # check.sh runs the second pass on Linux only (record 0083 item 9)
                            self.assertEqual(runners, ["libcxx"] if platform == "linux" else [])
                            continue
                        if tier == "pr" and stage == cp.PR_TIER_SKIPS:
                            self.assertEqual(runners, [])
                            continue
                        self.assertTrue(runners, stage)
                        if who == "static":
                            self.assertEqual(runners, ["static"])
                    # the second pass is a second run of the slices' tests, not a slice of them
                    share = sum((cp.select_tests(p, tests) for p in names if p != "libcxx"), [])
                    self.assertEqual(sorted(share), sorted(n for n, long in tests if not long))
                    self.assertEqual(cp.verify([sum(1 for p in names if p.startswith("tests-"))], tests), [])
                    # `long = true` adds the part to the full check and never to the PR tier
                    both = {"macos": 8, "linux": 8, "long": True, "pr_macos": 4, "pr_linux": 4}
                    self.assertEqual("long" in ci_profile.parts_of(both, tier)[platform], tier == "full")
                    self.assertNotIn("long", names)


_resolve = Path.resolve


class PrTierPartsTests(unittest.TestCase):
    """The PR tier in parts (question 656), on the real tree: run_tests.py chooses the tests whose Silicon runs one test at a
    time (PrTier.selects), so the parts' choices must be exactly the unsplit tier's, each test in one part."""

    COUNTS = (1, 2, 3, 4, 5, 8)

    @staticmethod
    def table_counts():
        """The number of slices the toolchains file asks for: the PR tier's and the full check's, for each platform."""
        import tomllib
        table = tomllib.loads((HERE / "ci_toolchains.toml").read_text(encoding="utf-8"))["parts"]
        return {table[key] for key in ("pr_macos", "pr_linux", "macos", "linux")}

    @classmethod
    def setUpClass(cls):
        # the tier reads each test's includes at every selection: read each once (the files do not change in the test)
        import functools
        for patcher in (mock.patch.object(rt, "helpers_included", functools.cache(rt.helpers_included)),
                        # and each path is resolved once: the same answers, five times faster
                        mock.patch.object(Path, "resolve", functools.cache(lambda self, strict=False: _resolve(self, strict=strict)))):
            patcher.start()
            cls.addClassCleanup(patcher.stop)
        cls.tests = cp.universe()
        cls.names = [name for name, _ in cls.tests]
        cls.longs = {name for name, long in cls.tests if long}
        cls.rest = [name for name, long in cls.tests if not long]
        # a real test that includes a helper header, the header, a doc example, and some tests of several areas
        cls.with_helper = next((name, h) for name in cls.rest for h in rt.helpers_included(ROOT / name))
        cls.helper = cls.with_helper[1]
        cls.doc = next(n for n in cls.rest if n.startswith("doc/"))
        cls.some = [cls.rest[i] for i in range(0, len(cls.rest), 97)]

    def tier(self, *changed):
        return rt.PrTier("0" * 40, {(ROOT / name).resolve() if isinstance(name, str) else name.resolve() for name in changed})

    def selected(self, tier, part):
        """The tests of the part that the tier makes Silicon runs for: PrTier.selects over the part's own files, as run_tests.py
        does when a part hands it its files (a pure function of the test: no other test of the invocation enters)."""
        return {name for name in cp.select_tests(part, self.tests) if tier.selects(ROOT / name)}

    def change_sets(self):
        return {"nothing": self.tier(), "one test": self.tier(self.with_helper[0]), "the helper header": self.tier(self.helper),
                "many": self.tier(*self.some), "a long test": self.tier(next(n for n in self.names if n in self.longs))}

    def test_the_union_of_the_parts_is_the_unsplit_selection(self):
        # for every count the toolchains file asks for (pr_macos, pr_linux, macos, linux) and for 1, 2, 3, 5, 8, each part's
        # selection is taken over that part's own files (PrTier.selects, as run_tests.py makes it when a part hands it its
        # files), and the parts together are compared with the selection over all the tests (the unsplit tier's)
        counts = sorted(set(self.COUNTS) | self.table_counts())
        self.assertTrue(self.table_counts() <= set(counts))
        for label, tier in self.change_sets().items():
            unsplit = {name for name in self.rest if tier.selects(ROOT / name)}
            for n in counts:
                shares = [self.selected(tier, f"tests-{k}-of-{n}") for k in range(1, n + 1)]
                with self.subTest(change=label, n=n):
                    self.assertEqual(set().union(*shares), unsplit)
                    self.assertEqual(sum(len(s) for s in shares), len(unsplit), "a test selected in two parts")
                    # the long tier is in no part of the PR tier, and PrTier never selects a long test
                    self.assertFalse(unsplit & self.longs)
                    self.assertFalse(set().union(*shares) & self.longs)

    def test_a_changed_test_runs_in_exactly_one_part_with_silicon(self):
        # a changed test reaches Silicon in the tier (`selects`), and it is in the one part its path hashes to
        changed = self.tier(*self.some)
        for n in sorted({3, 4, 8} | self.table_counts()):
            for name in self.some:
                owners = [f"tests-{k}-of-{n}" for k in range(1, n + 1) if name in cp.select_tests(f"tests-{k}-of-{n}", self.tests)]
                with self.subTest(n=n, test=name):
                    self.assertEqual(owners, [cp.part_of(name, False, n)])
                    self.assertTrue(changed.selects(ROOT / name))
                    self.assertIn(name, cp.select_tests(owners[0], self.tests))

    def test_a_changed_helper_selects_the_tests_that_include_it_each_in_its_own_part(self):
        tier = self.tier(self.helper)
        including = {name for name in self.rest if self.helper in rt.helpers_included(ROOT / name)}
        self.assertIn(self.with_helper[0], including)
        calm = self.tier()
        for n in (4, 5):
            for name in including:
                with self.subTest(n=n, test=name):
                    self.assertTrue(tier.selects(ROOT / name))
                    self.assertIn(name, cp.select_tests(cp.part_of(name, False, n), self.tests))
        # the helper alone does it: with nothing changed, a test that includes it is selected only if it is a doc example or in the sample
        for name in including:
            self.assertEqual(calm.selects(ROOT / name), rt.in_pr_sample(ROOT / name) or rt._under(ROOT / name, rt.DOC_EXAMPLES))

    def test_the_selection_without_a_change_is_the_sample_and_the_doc_examples(self):
        tier = self.tier()
        self.assertEqual({name for name in self.rest if tier.selects(ROOT / name)},
                         {name for name in self.rest if rt.in_pr_sample(ROOT / name) or rt._under(ROOT / name, rt.DOC_EXAMPLES)})

    def test_each_part_hands_run_tests_its_own_files_and_the_base(self):
        calls = []
        for base in ("origin/main", ""):
            for part in ("tests-1-of-4", "tests-4-of-4"):
                with self.subTest(base=base, part=part), mock.patch.object(rt, "main", lambda argv: calls.append(argv) or 0), \
                        mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": base}), mock.patch.object(rt, "install_stop_handlers"):
                    calls.clear()
                    self.assertEqual(cp.run_tests_of(part), 0)
                    self.assertEqual(len(calls), 1)
                    prefix = [f"--pr-base={base}"] if base else []
                    self.assertEqual(calls[0], prefix + [str(ROOT / name) for name in cp.select_tests(part, self.tests)])

    def test_each_part_hands_run_tests_its_vir_share_and_the_base(self):
        with tempfile.TemporaryDirectory() as d:
            directory = Path(d)
            for i in range(103):
                (directory / f"case_{i:03}.vpr").write_text("", encoding="utf-8")
            calls = []
            shares = []
            for k in range(1, 5):
                part = f"tests-{k}-of-4"
                with mock.patch.object(rt, "main", lambda argv: calls.append(argv) or 0), mock.patch.object(rt, "install_stop_handlers"), \
                        mock.patch.object(subprocess, "run", lambda *a, **kw: subprocess.CompletedProcess(a, 0)), \
                        mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": "origin/main"}):
                    calls.clear()
                    self.assertEqual(cp.run_vir(part, directory, 103), 0)
                    self.assertEqual(len(calls), 1)
                    self.assertEqual(calls[0][0], "--pr-base=origin/main")
                    self.assertEqual(calls[0][1:3], ["--expect-passed", str(len(calls[0]) - 3)])
                    shares.append(calls[0][3:])
            self.assertEqual(sorted(sum(shares, [])), sorted(str(f) for f in directory.glob("*.vpr")))
            self.assertEqual(len(sum(shares, [])), 103, "a case in two shares")

    def test_a_part_with_nothing_to_run_is_red(self):
        # an empty share never ends green (a part never skips what it owns, nor reports a part it did not run)
        with mock.patch.object(rt, "main", lambda argv: self.fail("run_tests.py ran")), \
                mock.patch.object(cp, "universe", lambda root=ROOT: [("tests/a/x.c", False)]), \
                mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": "origin/main"}):
            n = 3
            empty = next(f"tests-{k}-of-{n}" for k in range(1, n + 1) if cp.slice_of("tests/a/x.c", n) != k)
            self.assertEqual(cp.run_tests_of(empty), 1)
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "only.vpr").write_text("", encoding="utf-8")
            empty = next(f"tests-{k}-of-3" for k in range(1, 4) if cp.slice_of("only.vpr", 3) != k)
            with mock.patch.object(rt, "main", lambda argv: self.fail("run_tests.py ran")), \
                    mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": "origin/main"}):
                self.assertEqual(cp.run_vir(empty, Path(d), 1), 1)

    def test_a_helper_that_fails_stops_the_part_red(self):
        # an environment check.sh's validate would have refused is refused by the commands themselves
        with mock.patch.object(rt, "main", lambda argv: self.fail("run_tests.py ran")):
            for env in ({"CERASTES_CHECK_BASE": "x", "CERASTES_LONG": "1"},):
                with mock.patch.dict(os.environ, env):
                    with self.assertRaises(cp.PartError):
                        cp.run_tests_of("tests-1-of-4")
                    with self.assertRaises(cp.PartError):
                        cp.run_vir("tests-1-of-4", Path("/nonexistent"), 1)
                    self.assertEqual(cp.main(["run-tests", "tests-1-of-4"]), 2)
            with mock.patch.dict(os.environ, {"CERASTES_CHECK_BASE": "x", "CERASTES_LONG": "1"}):
                self.assertEqual(cp.main(["run-tests", "long"]), 2)


def setUpModule():
    # the PR-tier CI job's own environment (CERASTES_CHECK_BASE, CERASTES_CHECK_PART, CERASTES_LONG) is not the one
    # these tests are about: each sets what it means
    global _saved
    _saved = {k: os.environ.pop(k) for k in ("CERASTES_CHECK_BASE", "CERASTES_CHECK_PART", "CERASTES_LONG", "CERASTES_CHECK_KEEP_GOING")
              if k in os.environ}


def tearDownModule():
    os.environ.update(_saved)


if __name__ == "__main__":
    unittest.main()
