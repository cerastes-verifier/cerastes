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


class StageTests(unittest.TestCase):
    PARTS = ("static", "tests-1-of-3", "tests-2-of-3", "tests-3-of-3", "long")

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
                else:
                    self.assertEqual(runners, [p for p in self.PARTS if p != "static"])

    def test_an_unknown_stage_is_refused(self):
        with self.assertRaises(cp.PartError):
            cp.runs("static", "no such stage")
        with self.assertRaises(cp.PartError):  # and in the PR tier
            cp.runs("static", "no such stage", {"CERASTES_CHECK_BASE": "x"})

    def test_the_pr_tier_runs_the_stages_of_the_unsplit_pr_tier(self):
        # the unsplit PR tier runs every stage but the token table (check.sh: `if [[ -z "$pr_base" ]]`); a part that ran it
        # would add a stage, and one that dropped another would lose one
        pr = {"CERASTES_CHECK_BASE": "origin/main"}
        for part in ("static", "tests-1-of-4", "tests-4-of-4"):
            for stage in cp.STAGES:
                with self.subTest(part=part, stage=stage):
                    self.assertEqual(cp.runs(part, stage, pr), False if stage == "token table" else cp.runs(part, stage, {}))
        self.assertEqual([s for s in cp.STAGES if not any(cp.runs(p, s, pr) for p in ("static", "tests-1-of-4"))], ["token table"])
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
            self.assertRegex(text, r'(?m)^(if|elif) runs "?' + re.escape(m.group(1)) + r'"?; then$', m.group(1))
        self.assertIn('elif runs tests; then', "\n".join(lines))


class SandboxTests(unittest.TestCase):
    """check.sh as it is, run on a tree whose commands are stubs that write down what they were asked to do."""

    STUB_PYTHON = """#!{python}
import os, sys
args = sys.argv[1:]
line = "python3 " + " ".join(args)
corpus = os.environ.get("CERASTES_TOKEN_CORPUS")
if corpus:
    line += " [CORPUS=" + corpus + "]"
if os.environ.get("CERASTES_REQUIRE_E2E"):
    line += " [E2E=" + os.environ["CERASTES_REQUIRE_E2E"] + "]"
with open(os.environ["SANDBOX_LOG"], "a", encoding="utf-8") as f:
    f.write(line + "\\n")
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
                     for part in ("static", "tests-1-of-3", "tests-2-of-3", "tests-3-of-3", "long")}
        # the parts in the PR tier (question 656): the same parts of the same script, CERASTES_CHECK_BASE set
        cls.pr_default = cls.run_check(cls, cls.text, base="origin/main")
        cls.pr_parts = {part: cls.run_check(cls, cls.text, part=part, base="origin/main")
                        for part in ("static", "tests-1-of-3", "tests-2-of-3", "tests-3-of-3")}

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
        "python3 scripts/run_tests.py --check-headers",
        "python3 scripts/check_doc_examples.py",
        "python3 scripts/vlibc_tree.py resolve",
        "python3 scripts/vlibc_contracts.py check --include-dir y/include/vlibc --list tests/vlibc/trusted_contracts.txt",
        "python3 scripts/mutate.py --validate",
        "python3 scripts/check_parts.py verify",
        "scripts/check_edg_config.sh",
        "scripts/check_edg_options.sh",
        "scripts/check_vlibc_headers.sh",
        "python3 scripts/run_selftests.py [E2E=1]",
        "python3 scripts/run_tests.py --pr-base={base} [E2E=1]",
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
        slices = [p for p in self.parts if p != "static"]
        # replaced by the part's own form
        replaced = {
            "python3 scripts/run_tests.py --pr-base=",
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
        slices = [p for p in self.pr_parts if p != "static"]
        replaced = {
            f"python3 scripts/run_tests.py --pr-base={base}",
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
        self.assertEqual(ci_profile.load_parts(), {platform: ci_profile.part_names(table[platform], table["long"])
                                                   for platform in ("macos", "linux")})
        # the PR tier has its own counts and never the long tier
        self.assertEqual(ci_profile.load_parts(tier="pr"), {platform: ci_profile.part_names(table[f"pr_{platform}"])
                                                            for platform in ("macos", "linux")})
        self.assertEqual((table["pr_macos"], table["pr_linux"]), (4, 4))  # question 656: the measured jobs fit four parts
        self.assertEqual(ci_profile.parts_of(table, "pr")["linux"], ["static", *(f"tests-{k}-of-4" for k in range(1, 5))])
        with self.assertRaises(ci_profile.ProfileError):
            ci_profile.parts_of(table, "nightly")

    def test_the_names_are_check_parts_names(self):
        for slices in (1, 2, 8, 64):
            for long in (False, True):
                names = ci_profile.part_names(slices, long)
                self.assertEqual(len(names), 1 + slices + long)
                self.assertEqual(len(set(names)), len(names))
                self.assertEqual(names[0], "static")
                kinds = [cp.parse(n) for n in names]
                self.assertEqual([k for k in kinds if k[0] == "tests"], [("tests", i, slices) for i in range(1, slices + 1)])
                self.assertEqual(sum(1 for k in kinds if k[0] == "long"), int(long))
        self.assertEqual(ci_profile.parts_of({}), {})

    def test_the_schedule_and_a_dispatch_run_every_part_of_every_profile(self):
        profiles = ci_profile.load()
        parts = ci_profile.load_parts()
        self.assertTrue(parts)
        for event in ("schedule", "workflow_dispatch"):
            names = ci_profile.select(profiles, event, "all" if event == "workflow_dispatch" else "")
            got = ci_profile.matrices(profiles, names, parts)
            for platform in ("macos", "linux"):
                for name in (n for n in names if profiles[n]["platform"] == platform):
                    entries = [e for e in got[platform] if e["profile"] == name]
                    with self.subTest(event=event, profile=name):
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
            for platform, name in (("macos", "macos-27"), ("linux", "ubuntu-26.04")):
                entries = got[platform]
                self.assertEqual([e["part"] for e in entries], ["static", *(f"tests-{k}-of-4" for k in range(1, 5))])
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
            self.assertEqual(len(labels), 11, "a push or pull request is eleven check jobs")

    def test_the_matrix_command_per_event(self):
        # the command the workflow runs (ci_profile.py matrix --event E): the PR tier's entries carry parts, the full check's its own
        def entries(event, *extra):
            out = subprocess.run([sys.executable, "-I", str(HERE / "ci_profile.py"), "matrix", "--event", event, *extra],
                                 capture_output=True, text=True, check=True).stdout
            import json
            return {line.split("=", 1)[0]: json.loads(line.split("=", 1)[1]) for line in out.splitlines()}
        for event in ("push", "pull_request"):
            got = entries(event)
            self.assertEqual([e["part"] for e in got["macos"]], ["static", "tests-1-of-4", "tests-2-of-4", "tests-3-of-4", "tests-4-of-4"])
            self.assertEqual([e["part"] for e in got["linux"]], ["static", "tests-1-of-4", "tests-2-of-4", "tests-3-of-4", "tests-4-of-4"])
        for event in ("schedule", "workflow_dispatch"):
            got = entries(event)
            self.assertEqual({e["part"] for e in got["macos"]}, {"static", *(f"tests-{k}-of-8" for k in range(1, 9))})
        # and the `parts` command, with the event
        def parts(*args):
            return subprocess.run([sys.executable, "-I", str(HERE / "ci_profile.py"), "parts", *args], capture_output=True,
                                  text=True, check=True).stdout.split()
        self.assertEqual(parts("linux", "--event", "push"), ["static", "tests-1-of-4", "tests-2-of-4", "tests-3-of-4", "tests-4-of-4"])
        self.assertEqual(len(parts("linux")), 9)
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
                        if tier == "pr" and stage == cp.PR_TIER_SKIPS:
                            self.assertEqual(runners, [])
                            continue
                        self.assertTrue(runners, stage)
                        if who == "static":
                            self.assertEqual(runners, ["static"])
                    share = sum((cp.select_tests(p, tests) for p in names), [])
                    self.assertEqual(sorted(share), sorted(n for n, long in tests if not long))
                    self.assertEqual(cp.verify([len(names) - 1 - (1 if "long" in names else 0)], tests), [])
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
        for n in (3, 4, 8):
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
    _saved = {k: os.environ.pop(k) for k in ("CERASTES_CHECK_BASE", "CERASTES_CHECK_PART", "CERASTES_LONG") if k in os.environ}


def tearDownModule():
    os.environ.update(_saved)


if __name__ == "__main__":
    unittest.main()
