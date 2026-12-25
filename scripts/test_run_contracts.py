#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test of scripts/run_contracts.py (decision 0008, "Amended by S17"): the lane must prove something.

  * the `run-contracts` lines: what parses, and each way of saying too little or something unreadable;
  * the verdicts, each with a run that must not satisfy it;
  * the canary and the whole lane over small fake compilers (one that ignores contracts and one that always fails must
    each make everything red), the availability rules, the default selection and the sweep;
  * the two headers: every macro and every function or member that cerastes.h offers exists in cerastes_run.h, with
    copies that lose or gain a name;
  * with the real compiler, where the lane runs: cerastes_run.h is a system header, so it is built for warnings of its
    own with -Wsystem-headers, and without the pragma; a violation names the macro; the page quotes what its example
    prints and what the compiler says of a parameter that is not `const`;
  * the names of cerastes_run.h: none that a macro of a program could replace;
  * check.sh runs the lane, in the pinned form.
"""

from __future__ import annotations

import contextlib
import io
import os
import re
import resource
import signal
import subprocess
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path
from unittest import mock

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import run_contracts as rc  # noqa: E402

ROOT = HERE.parent
HEADER = ROOT / "include" / "cerastes.h"
RUN_HEADER = ROOT / "include" / "cerastes_run.h"


# ---------------------------------------------------------------------------
# A compiler made of Python: what a program does is written in its source
# ---------------------------------------------------------------------------

# `// fake[<level>|plain]: <action>`, the action one of: ok, stops <kind> <line>, exit <status>, print <text>,
# violate-elsewhere <kind> <line>, abort, refuse <text>, hang, silent-abort, extra <kind> <line>.
FAKE_COMPILER = r'''#!{python}
import os, sys
MODE = "{mode}"
args = sys.argv[1:]
if "-dM" in args:
    print("#define __GNUC__ {major}")
    sys.exit(0)
if MODE == "fail":
    print("cc1plus: error: nothing works", file=sys.stderr)
    sys.exit(1)
source = next(a for a in args if a.endswith((".cpp", ".c")))
out = args[args.index("-o") + 1]
text = open(source).read()
level = "plain"
for a in args:
    if a.startswith("-DCERASTES_RUN_CONTRACTS="):
        level = a.split("=")[1]
action = "ok"
if os.path.basename(source) == "canary_stop.cpp":
    action = "ok" if level == "plain" or MODE == "ignore" else "stops pre 3"
for line in text.split("\n"):
    mark = "// fake[%s]:" % level
    if line.startswith(mark):
        action = line[len(mark):].strip()
if MODE == "ignore" and action.startswith("stops"):
    action = "ok"
word, _, rest = action.partition(" ")
if word == "refuse":
    print("%s:3:1: error: %s" % (source, rest), file=sys.stderr)
    print("%s:4:1: error: a second one" % source, file=sys.stderr)
    sys.exit(1)
body = ["import os, sys, time"]
violation = lambda kind, file, line: (
    "contract violation in function int f(int) at %s:%s: n > 0\n"
    "[assertion_kind: %s, semantic: enforce, mode: predicate_false, terminating: yes]\n"
    "terminate called without an active exception\n" % (file, line, kind))
if word in ("stops", "violate-elsewhere", "extra"):
    kind, line = rest.split()
    message = violation(kind, source if word != "violate-elsewhere" else "/elsewhere.cpp", line)
    if word == "extra":
        body.append("print('beside', flush=True)")
    body.append("sys.stderr.write(%r); sys.stderr.flush(); os.abort()" % message)
elif word == "silent-abort":
    body.append("os.abort()")
elif word == "exit":
    body.append("sys.exit(%s)" % rest)
elif word == "print":
    body.append("print(%r)" % rest)
elif word == "hang":
    body.append("time.sleep(60)")
elif word == "core":
    body.append("import resource; sys.exit(0 if resource.getrlimit(resource.RLIMIT_CORE)[0] <= 1 else 9)")
with open(out, "w") as f:
    f.write("#!{python}\n" + "\n".join(body) + "\n")
os.chmod(out, 0o755)
'''


class Fake(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.tmp = Path(self.directory.name).resolve()

    def compiler(self, mode: str = "good", major: int = 16, name: str = "fake-g++") -> str:
        path = self.tmp / name
        path.write_text(FAKE_COMPILER.replace("{python}", sys.executable).replace("{mode}", mode)
                        .replace("{major}", str(major)), encoding="utf-8")
        path.chmod(0o755)
        return str(path)

    def source(self, name: str, *lines: str) -> Path:
        """A test file of `lines` (a header), in the directory `tests`."""
        path = self.tmp / "tests" / name
        path.parent.mkdir(exist_ok=True)
        path.write_text("\n".join(lines) + "\nint main() {}\n", encoding="utf-8")
        return path

    def run_main(self, *argv: str) -> "tuple[int, str]":
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            status = rc.main(list(argv))
        return status, out.getvalue()


class ParsePlanTests(unittest.TestCase):
    def plan(self, *lines):
        return rc.parse_plan("\n".join(lines) + "\nint main() {}\n")

    def bad(self, *lines, contains=""):
        with self.assertRaises(rc.HeaderError) as caught:
            self.plan(*lines)
        self.assertIn(contains, str(caught.exception))

    def test_ok_covers_both_levels(self):
        plan = self.plan("// expect: verified", "// run-contracts: ok")
        self.assertEqual(plan.verdicts, {1: rc.Verdict("ok"), 2: rc.Verdict("ok")})

    def test_each_level_by_itself(self):
        plan = self.plan("// run-contracts: 1 ok", "// run-contracts: 2 stops post @ L14",
                         "// run-contracts: 3 refused must be 1 or 2 @ none")
        self.assertEqual(plan.verdicts[1], rc.Verdict("ok"))
        self.assertEqual(plan.verdicts[2], rc.Verdict("stops", contract="post", line=14))
        self.assertEqual(plan.verdicts[3], rc.Verdict("refused", text="must be 1 or 2", line=0))
        at = self.plan("// run-contracts: 1 refused a @ b @ L7", "// run-contracts: 2 refused x @ L12").verdicts
        self.assertEqual(at, {1: rc.Verdict("refused", text="a @ b", line=7), 2: rc.Verdict("refused", text="x", line=12)})

    def test_ok_covers_the_two_levels_and_no_other(self):
        plan = self.plan("// run-contracts: 3 ok", "// run-contracts: ok")
        self.assertEqual(sorted(plan.verdicts), [1, 2, 3])
        self.assertEqual(sorted(self.plan("// run-contracts: ok", "// run-contracts: 3 ok").verdicts), [1, 2, 3])

    def test_flags_with_refusals(self):
        plan = self.plan("// run-contracts-flags: -std=c++20", "// run-contracts: 1 refused x @ none",
                         "// run-contracts: 2 refused x @ none")
        self.assertEqual(plan.flags, ("-std=c++20",))

    def test_a_test_that_says_nothing_is_an_error(self):
        self.bad("// expect: verified", contains="no `// run-contracts:` line")
        self.bad("", contains="no `// run-contracts:` line")

    def test_a_level_left_out_is_an_error(self):
        self.bad("// run-contracts: 1 ok", contains="level 2")
        self.bad("// run-contracts: 2 stops pre @ L3", contains="level 1")
        self.bad("// run-contracts: 3 refused x @ L1", contains="level 1, 2")

    def test_a_level_named_twice_is_an_error(self):
        self.bad("// run-contracts: ok", "// run-contracts: 1 ok", contains="named twice")
        self.bad("// run-contracts: ok", "// run-contracts: ok", contains="covers both levels")
        self.bad("// run-contracts: 1 ok", "// run-contracts: ok", contains="covers both levels")
        self.bad("// run-contracts: 1 ok", "// run-contracts: 1 ok", "// run-contracts: 2 ok", contains="named twice")

    def test_lines_that_cannot_be_read_are_errors(self):
        for line in ("// run-contracts:", "// run-contracts: fine", "// run-contracts: 2 stops @ L3",
                     "// run-contracts: 2 stops pre L3", "// run-contracts: 2 stops pre @ L0",
                     "// run-contracts: 2 stops precondition @ L3", "// run-contracts: 2 refused",
                     "// run-contracts: 2 ok extra", "// run-contracts: stops pre @ L3",
                     "// run-contracts: refused x @ L3", "// run-contracts:  2 ok , 1 ok",
                     # a refusal names its line, or `none`
                     "// run-contracts: 2 refused x", "// run-contracts: 2 refused x @ 3", "// run-contracts: 2 refused x @ L0",
                     "// run-contracts: 2 refused x @ Lnone", "// run-contracts: 2 refused @ L3",
                     "// run-contracts: 2 refused x@ L3"):
            with self.subTest(line):
                self.bad(line)

    def test_a_near_miss_is_an_error_not_a_comment(self):
        for line in ("// run-contract: ok", "// Run-Contracts: ok", "// run contracts: ok", "// run_contracts: ok"):
            with self.subTest(line):
                self.bad(line, "// run-contracts: ok", contains="looks like")

    def test_a_line_after_the_code_is_an_error(self):
        with self.assertRaises(rc.HeaderError):
            rc.parse_plan("// run-contracts: ok\nint main() {}\n// run-contracts: 2 ok\n")

    def test_flags_may_not_disable_contracts_under_a_positive_verdict(self):
        self.bad("// run-contracts-flags: -std=c++20", "// run-contracts: ok", contains="refused")
        self.bad("// run-contracts-flags: -std=c++20", "// run-contracts: 1 refused x @ none", "// run-contracts: 2 ok",
                 contains="refused")
        self.bad("// run-contracts-flags:", "// run-contracts: 1 refused x @ none", "// run-contracts: 2 refused x @ none")


def done(code, stdout="", stderr=""):
    return subprocess.CompletedProcess(["x"], code, stdout, stderr)


def violation(kind="pre", file="/s/t.cpp", line=7, mode="predicate_false", last="terminate called without an active exception"):
    return (f"contract violation in function int f(int) at {file}:{line}: n > 0\n"
            f"[assertion_kind: {kind}, semantic: enforce, mode: {mode}, terminating: yes]\n{last}\n")


class JudgeTests(unittest.TestCase):
    STOPS = rc.Verdict("stops", contract="pre", line=7)

    def judge(self, verdict, build=None, ran=None):
        return rc.judge(verdict, done(0) if build is None else build, ran, "/s/t.cpp")

    def test_ok(self):
        self.assertEqual(self.judge(rc.Verdict("ok"), ran=done(0)), [])
        for ran in (done(1), done(-6, stderr=violation()), done(0, stdout="x"), done(0, stderr="x"), None):
            with self.subTest(ran=ran):
                self.assertNotEqual(self.judge(rc.Verdict("ok"), ran=ran), [])
        self.assertNotEqual(self.judge(rc.Verdict("ok"), build=done(1, stderr="t.cpp:1:1: error: no")), [])

    def test_stops(self):
        self.assertEqual(self.judge(self.STOPS, ran=done(-signal.SIGABRT, stderr=violation())), [])
        wrong = {
            "another kind": done(-6, stderr=violation(kind="post")),
            "another line": done(-6, stderr=violation(line=8)),
            "another file": done(-6, stderr=violation(file="/s/u.cpp")),
            "no violation text": done(-6, stderr="terminate called\n"),
            "no text at all": done(-6),
            "another signal": done(-11, stderr=violation()),
            "no signal": done(1, stderr=violation()),
            "it passed": done(0),
            "text after": done(-6, stderr=violation() + "more\n"),
            "text before": done(-6, stderr="start\n" + violation()),
            "two violations": done(-6, stderr=violation() + violation()),
            "standard output": done(-6, stdout="start\n", stderr=violation()),
            "a throwing predicate": done(-6, stderr=violation(last="terminate called after throwing an instance of 'int'")),
            "an exception while evaluating": done(-6, stderr=violation(mode="evaluation_exception")),
            "too slow": None,
        }
        for name, ran in wrong.items():
            with self.subTest(name):
                self.assertNotEqual(self.judge(self.STOPS, ran=ran), [], name)

    def test_refused(self):
        verdict = rc.Verdict("refused", text="must be const", line=3)
        good = done(1, stderr="/s/t.cpp: In function:\n/s/t.cpp:3:1: error: the parameter must be const\n/s/t.cpp:4: error: other\n")
        self.assertEqual(self.judge(verdict, build=good), [])
        self.assertEqual(self.judge(verdict, build=done(1, stderr="/s/t.cpp:3: error: must be const\n")), [])
        for name, build in {
                "compiled": done(0),
                "another error first": done(1, stderr="/s/t.cpp:1:1: error: something\n/s/t.cpp:3:1: error: must be const\n"),
                "only in a note": done(1, stderr="/s/t.cpp:1:1: error: something\n/s/t.cpp:3:1: note: must be const\n"),
                "at another line": done(1, stderr="/s/t.cpp:4:1: error: must be const\n"),
                "at a line that begins alike": done(1, stderr="/s/t.cpp:31:1: error: must be const\n"),
                "in another file": done(1, stderr="/s/h.h:3:1: error: must be const\n"),
                "in a file whose name ends alike": done(1, stderr="/x/s/t.cpp:3:1: error: must be const\n"),
                "with no position": done(1, stderr="cc1plus: error: must be const\n"),
                "a warning made an error": done(1, stderr="t.cpp:1:1: error: unused variable [-Werror=unused]\n"),
                "a crash": done(1, stderr="t.cpp:1:1: internal compiler error: must\n"),
                "killed": done(-9),
                "no message": done(1)}.items():
            with self.subTest(name):
                self.assertNotEqual(self.judge(verdict, build=build), [], name)
        self.assertNotEqual(self.judge(verdict, build=None) if False else rc.judge(verdict, None, None, "/s/t.cpp"), [])

    def test_refused_outside_the_test(self):
        verdict = rc.Verdict("refused", text="must be 1 or 2")
        for stderr in ("/s/h.h:3:1: error: #error \"must be 1 or 2\"\n", "cc1plus: error: must be 1 or 2\n"):
            with self.subTest(stderr):
                self.assertEqual(self.judge(verdict, build=done(1, stderr=stderr)), [])
        self.assertNotEqual(self.judge(verdict, build=done(1, stderr="/s/t.cpp:3:1: error: must be 1 or 2\n")), [])


class LaneTests(Fake):
    def lane(self, *argv, mode="good", major=16):
        return self.run_main("--cxx", self.compiler(mode, major), "-j", "4", *argv)

    def test_a_good_compiler_passes_each_verdict(self):
        self.source("a.cpp", "// run-contracts: ok")
        self.source("b.cpp", "// run-contracts: 1 ok", "// run-contracts: 2 stops post @ L5", "// fake[2]: stops post 5")
        self.source("c.cpp", "// run-contracts: 1 refused no such thing @ L3", "// run-contracts: 2 refused no such thing @ L3",
                  "// fake[1]: refuse there is no such thing", "// fake[2]: refuse there is no such thing")
        status, out = self.lane(str(self.tmp / "tests"))
        self.assertEqual(status, 0, out)
        self.assertTrue(out.rstrip().endswith("3 passed, 0 failed"), out)

    def test_a_compiler_that_ignores_contracts_makes_everything_red(self):
        self.source("a.cpp", "// run-contracts: ok")
        status, out = self.lane(str(self.tmp / "tests"), mode="ignore")
        self.assertEqual(status, 1, out)
        self.assertIn("canary canary_stop.cpp", out)
        self.assertNotIn("PASS", out)
        self.assertIn("0 passed, 1 failed", out)

    def test_a_compiler_that_always_fails_makes_everything_red(self):
        # also a `refused` test: it must not count the failing of everything as the refusal it expects
        self.source("a.cpp", "// run-contracts: 1 refused nothing works @ none", "// run-contracts: 2 refused nothing works @ none")
        status, out = self.lane(str(self.tmp / "tests"), mode="fail")
        self.assertEqual(status, 1, out)
        self.assertIn("canary canary_quiet.cpp", out)
        self.assertNotIn("PASS", out)

    def test_each_wrong_program_fails(self):
        for n, (line, header) in enumerate((
                ("// fake[2]: stops post 6", "// run-contracts: 2 stops post @ L5"),
                ("// fake[2]: stops pre 5", "// run-contracts: 2 stops post @ L5"),
                ("// fake[2]: violate-elsewhere post 5", "// run-contracts: 2 stops post @ L5"),
                ("// fake[2]: silent-abort", "// run-contracts: 2 stops post @ L5"),
                ("// fake[2]: extra post 5", "// run-contracts: 2 stops post @ L5"),
                ("// fake[2]: ok", "// run-contracts: 2 stops post @ L5"),
                ("// fake[2]: print hello", "// run-contracts: 2 ok"),
                ("// fake[2]: exit 3", "// run-contracts: 2 ok"),
                ("// fake[2]: stops pre 3", "// run-contracts: 2 ok"),
                ("// fake[2]: refuse broke", "// run-contracts: 2 ok"),
                ("// fake[2]: ok", "// run-contracts: 2 refused broke @ L3"),
                ("// fake[2]: refuse broke", "// run-contracts: 2 refused broke @ L4"),
                ("// fake[2]: refuse broke", "// run-contracts: 2 refused broke @ none"))):
            with self.subTest(line=line, header=header):
                path = self.source(f"w{n}.cpp", "// run-contracts: 1 ok", header, line)
                status, out = self.lane(str(path))
                self.assertEqual(status, 1, out)
                self.assertIn("FAIL", out)

    def test_a_hanging_program_fails(self):
        path = self.source("h.cpp", "// run-contracts: ok", "// fake[2]: hang")
        with mock.patch.object(rc, "RUN_TIMEOUT_S", 1):
            status, out = self.lane(str(path))
        self.assertEqual(status, 1, out)
        self.assertIn("did not finish in time", out)

    def test_a_test_without_lines_fails(self):
        self.source("a.cpp", "// run-contracts: ok")
        self.source("b.cpp", "// expect: verified")
        status, out = self.lane(str(self.tmp / "tests"))
        self.assertEqual(status, 1, out)
        self.assertIn("1 passed, 1 failed", out)
        self.assertIn("no `// run-contracts:` line", out)

    def test_both_optimisation_levels_are_built_and_run(self):
        commands = []
        real = rc.compile_command
        def spy(*args, **kwargs):
            commands.append(real(*args, **kwargs))
            return commands[-1]
        path = self.source("a.cpp", "// run-contracts: ok")
        with mock.patch.object(rc, "compile_command", spy):
            status, out = self.lane(str(path))
        self.assertEqual(status, 0, out)
        ours = [c for c in commands if str(path) in c]
        self.assertEqual(sorted((("-O0" in c, "-O2" in c), next(a for a in c if a.startswith("-D"))) for c in ours),
                         sorted((opt, f"-DCERASTES_RUN_CONTRACTS={n}") for n in (1, 2) for opt in ((True, False), (False, True))))
        for command in ours:
            for flag in ("-std=c++26", "-fcontracts", "-Wall", "-Wextra", "-Werror"):
                self.assertIn(flag, command)

    def test_a_c_test_is_compiled_as_c(self):
        command = rc.compile_command("g++", Path("/s/a.c"), Path("/o"), 2, "-O0", None, [])
        self.assertIn("-std=c23", command)
        self.assertNotIn("-fcontracts", command)
        self.assertLess(command.index("-x"), command.index("/s/a.c"))

    def test_the_programs_run_without_a_core(self):
        before = resource.getrlimit(resource.RLIMIT_CORE)
        self.addCleanup(resource.setrlimit, resource.RLIMIT_CORE, before)
        if before[1] == 0:
            self.skipTest("this shell forbids core dumps already")
        resource.setrlimit(resource.RLIMIT_CORE, (before[1], before[1]))
        path = self.source("a.cpp", "// run-contracts: ok", "// fake[1]: core", "// fake[2]: core")
        status, out = self.lane(str(path))
        self.assertEqual(status, 0, out)
        self.assertEqual(resource.getrlimit(resource.RLIMIT_CORE)[0], 1)


class AvailabilityTests(Fake):
    def test_on_linux_gcc_16_must_work(self):
        for platform in ("linux", "darwin"):
            self.assertIsNone(rc.availability(False, self.compiler(), self.tmp, platform))

    def test_an_older_gcc_or_no_compiler_is_a_note(self):
        self.assertIn("GCC 15", rc.availability(False, self.compiler(major=15), self.tmp, "linux"))
        self.assertIn("cannot be run", rc.availability(False, str(self.tmp / "nothing"), self.tmp, "linux"))
        self.assertIn("no g++", rc.availability(False, None, self.tmp, "linux"))

    def test_an_explicit_compiler_is_never_skipped(self):
        self.assertIsNone(rc.availability(True, self.compiler(major=15), self.tmp, "linux"))
        status, out = self.run_main("--cxx", self.compiler("ignore", 9), str(self.source("a.cpp", "// run-contracts: ok")))
        self.assertEqual(status, 1, out)

    def test_the_note_is_not_red_and_runs_nothing(self):
        path = self.source("a.cpp", "// run-contracts: ok")
        env = {"CERASTES_GCC_CXX": self.compiler(major=15)}
        with mock.patch.object(rc.rt, "load_env", return_value=env):
            status, out = self.run_main(str(path))
        self.assertEqual(status, 0, out)
        self.assertIn("run_contracts: not run", out)
        self.assertNotIn("PASS", out)

    def test_the_compiler_of_env_sh_comes_before_path(self):
        self.assertEqual(rc.find_compiler(None, {"CERASTES_GCC_CXX": "/x/g++-12", "PATH": str(self.tmp)}), "/x/g++-12")

    def test_the_highest_gcc_on_path(self):
        for name in ("g++-9", "g++-16", "g++-15", "g++", "g++-x", "gcc-20"):
            self.compiler(name=name)
        self.assertEqual(rc.find_compiler(None, {"PATH": str(self.tmp)}), str(self.tmp / "g++-16"))
        self.assertEqual(rc.find_compiler(None, {"CERASTES_GCC_CXX": "", "PATH": str(self.tmp)}), str(self.tmp / "g++-16"))

    def test_on_macos_the_canary_decides(self):
        path = self.source("a.cpp", "// run-contracts: ok")
        for mode, ran in (("ignore", False), ("good", True)):
            env = {"CERASTES_GCC_CXX": self.compiler(mode)}
            with mock.patch.object(rc.rt, "load_env", return_value=env), mock.patch.object(rc.sys, "platform", "darwin"):
                status, out = self.run_main(str(path))
            self.assertEqual(status, 0, out)
            self.assertEqual("PASS" in out, ran, out)
            self.assertEqual("not run" in out, not ran, out)
        env = {"CERASTES_GCC_CXX": self.compiler("ignore")}
        with mock.patch.object(rc.rt, "load_env", return_value=env), mock.patch.object(rc.sys, "platform", "linux"):
            status, out = self.run_main(str(path))
        self.assertEqual(status, 1, out)


class SelectionTests(Fake):
    def tree(self):
        tests = self.tmp / "tests" / "run_contracts" / "refused"
        tests.mkdir(parents=True)
        examples = self.tmp / "doc" / "modules" / "ROOT" / "examples" / "ordinary-compilers"
        examples.mkdir(parents=True)
        for path in (tests / "a.cpp", tests.parent / "b.c", examples / "run_contracts.cpp", examples / "predicates.cpp"):
            path.write_text("", encoding="utf-8")
        return examples

    def test_the_default_is_the_directory_and_the_run_contracts_examples(self):
        self.tree()
        names = sorted(p.name for p in rc.default_tests(self.tmp))
        self.assertEqual(names, ["a.cpp", "b.c", "run_contracts.cpp"])

    def test_no_test_at_all_is_an_error(self):
        with self.assertRaises(rc.UsageError):
            rc.default_tests(self.tmp)
        (self.tmp / "tests" / "run_contracts").mkdir(parents=True)
        with self.assertRaises(rc.UsageError):
            rc.default_tests(self.tmp)
        with self.assertRaises(rc.UsageError):
            rc.selected_tests([str(self.tmp / "tests")])

    def test_the_tree_has_tests(self):
        self.assertGreater(len(rc.default_tests()), 0)

    def test_every_test_of_the_tree_says_what_it_does(self):
        for path in rc.default_tests():
            with self.subTest(rc.relative(path)):
                rc.parse_plan(path.read_text(encoding="utf-8"))


class SweepTests(Fake):
    def verified(self, name, *lines, header=("// expect: verified",), main=True):
        path = self.tmp / "tests" / name
        path.parent.mkdir(exist_ok=True)
        path.write_text("\n".join((*header, *lines, "int main() {}" if main else "int f();")) + "\n", encoding="utf-8")
        return path

    def test_what_is_swept(self):
        self.verified("yes.cpp")
        self.verified("both.c", header=("// expect: verified", "// mode: c23, c++20"))
        self.verified("c.c")
        self.verified("error.cpp", header=("// expect: error precondition @ L3",))
        self.verified("nomain.cpp", "// int main() {}", "/* main() */", main=False)
        self.verified("string.cpp", 'const char* s = "int main()";', main=False)
        self.verified("elsewhere.cpp", header=("// expect: verified", "// mode: c++20; platform: macos"
                                               if rc.rt.HOST_PLATFORM == "linux" else "// mode: c++20; platform: linux"))
        found = sorted(p.name for p, _ in rc.sweep_programs([str(self.tmp / "tests")]))
        self.assertEqual(found, ["both.c", "yes.cpp"])

    def test_an_empty_sweep_is_an_error(self):
        (self.tmp / "tests").mkdir()
        with self.assertRaises(rc.UsageError):
            rc.sweep_programs([str(self.tmp / "tests")])

    def test_how_two_runs_compare(self):
        same = rc.compare_runs(done(3, "a"), done(3, "a"))
        self.assertEqual(same[0], "same")
        self.assertEqual(rc.compare_runs(done(0, "p=0x12"), done(0, "p=0x34"))[0], "same")
        for plain, opted, status in (
                (done(0), done(1), "DIFFERENT"), (done(0, "a"), done(0, "b"), "DIFFERENT"),
                (done(0), done(0, "", "e"), "DIFFERENT"), (done(0), None, "DIFFERENT"), (None, done(0), "DIFFERENT"),
                (None, None, "timeout"), (done(0), done(-6, stderr=violation()), "STOPPED"),
                (done(-6, stderr=violation()), done(-6, stderr=violation()), "STOPPED")):
            with self.subTest(status=status, plain=plain, opted=opted):
                self.assertEqual(rc.compare_runs(plain, opted)[0], status)
        self.assertIn("/s/t.cpp:7", rc.compare_runs(done(0), done(-6, stderr=violation()))[1])

    def test_errors_are_counted_by_cause(self):
        a = rc.normalized_error("/a/x.cpp:3:9: error: parameter ‘n’ must be const in line 3\n")
        b = rc.normalized_error("/b/y.cpp:30:1: error: parameter ‘total’ must be const in line 30\n")
        self.assertEqual(a, b)
        self.assertNotIn("/", a)
        self.assertNotEqual(a, rc.normalized_error("/a/x.cpp:3:9: error: ‘steps’ was not declared\n"))
        self.assertIn("undefined reference", rc.normalized_error("/usr/bin/ld: x.o: undefined reference to `f(int)'\n"))

    def test_the_sweep_over_a_fake_compiler(self):
        self.verified("same.cpp")
        self.verified("stopped.cpp", "// fake[1]: stops pre 3", "// fake[2]: stops pre 3")
        self.verified("refused.cpp", "// fake[1]: refuse ‘x’ is wrong", "// fake[2]: refuse ‘x’ is wrong")
        self.verified("base.cpp", "// fake[plain]: refuse no")
        self.verified("differs.cpp", "// fake[1]: print hello")
        report = self.tmp / "report.txt"
        status, out = self.run_main("--sweep", str(self.tmp / "tests"), "--level", "1", "--cxx", self.compiler(),
                                    "--report", str(report), "--opt", "O0")
        self.assertEqual(status, 1, out)
        text = report.read_text(encoding="utf-8")
        for name, verdict in (("same", "same"), ("stopped", "STOPPED"), ("refused", "refused"), ("base", "no-base"),
                              ("differs", "DIFFERENT")):
            self.assertRegex(text, rf"(?m)^{verdict}\t\S*{name}\.cpp\t-O0\t")
        self.assertIn("'X' is wrong", out)
        self.assertIn("2 stopped or different", out)

    def test_a_clean_sweep_is_green(self):
        self.verified("same.cpp", "// fake[2]: refuse not built")
        status, out = self.run_main("--sweep", str(self.tmp / "tests"), "--level", "2", "--cxx", self.compiler())
        self.assertEqual(status, 0, out)
        self.assertIn("-O2: 1 refused", out)

    def test_the_sweep_needs_the_canary(self):
        self.verified("same.cpp")
        status, out = self.run_main("--sweep", str(self.tmp / "tests"), "--level", "1", "--cxx", self.compiler("ignore"))
        self.assertEqual(status, 1, out)
        self.assertIn("no sweep", out)

    def test_bad_command_lines(self):
        for argv in (["--sweep"], ["--level", "1"], ["-j", "0"], ["--report", "x"]):
            with self.subTest(argv=argv), self.assertRaises(SystemExit), contextlib.redirect_stderr(io.StringIO()):
                rc.parse_args(argv)


# ---------------------------------------------------------------------------
# The two headers
# ---------------------------------------------------------------------------

# What cerastes.h offers and cerastes_run.h deliberately does not: (scope, name): why.
NOT_OFFERED = {("cerastes", "forall"): "record 0008 item 10: it does not compile under the opt-in; cerastes verify rejects it too"}
NAME_RE = re.compile(r"[A-Za-z_]\w*")
_STRIP_RE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def stripped(text: str) -> str:
    return _STRIP_RE.sub(lambda m: '""' if m.group(0)[0] == '"' else " ", text.replace("\\\n", " "))


def macro_names(text: str) -> set:
    return set(re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)", stripped(text)))


def _skip_group(tokens: list, i: int) -> int:
    """The index after the group that opens at tokens[i]."""
    pairs = {"(": ")", "{": "}", "<": ">", "[": "]"}
    opening, depth = tokens[i], 0
    while i < len(tokens):
        if tokens[i] == opening:
            depth += 1
        elif tokens[i] == pairs[opening]:
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return i


def _function_of(chunk: list) -> "tuple[str, int] | None":
    """(name, number of parameters) of a declaration that declares a function, else None."""
    words = list(chunk)
    while words and words[0] in ("public", "private", "protected") and len(words) > 1 and words[1] == ":":
        words = words[2:]
    i, out = 0, []
    while i < len(words):
        token = words[i]
        if token == "template" and i + 1 < len(words) and words[i + 1] == "<":
            i = _skip_group(words, i + 1)
        elif token in ("requires", "decltype", "__typeof__", "noexcept", "alignas", "__attribute__") and i + 1 < len(words) and words[i + 1] == "(":
            i = _skip_group(words, i + 1)
        elif token == "[" and i + 1 < len(words) and words[i + 1] == "[":
            i = _skip_group(words, i)
        else:
            out.append(token)
            i += 1
    if not out or out[0] in ("using", "typedef", "static_assert", "friend", "enum"):
        return None
    if "operator" in out:
        k = out.index("operator")
        name = "operator"
        k += 1
        if out[k] == "(" and out[k + 1] == ")":
            name, k = "operator()", k + 2
        else:
            while k < len(out) and out[k] != "(":
                name += out[k]
                k += 1
    else:
        if "(" not in out:
            return None
        k = out.index("(")
        if k == 0 or not NAME_RE.fullmatch(out[k - 1]):
            return None
        name = out[k - 1]
    if k >= len(out) or out[k] != "(":
        return None
    end = _skip_group(out, k)
    parameters = out[k + 1:end - 1]
    depth, commas = 0, 0
    for token in parameters:
        depth += token in ("(", "<", "[", "{")
        depth -= token in (")", ">", "]", "}")
        commas += token == "," and depth == 0
    return (name, 0 if parameters in ([], ["void"]) else commas + 1)


def declarations(text: str) -> set:
    """{(scope, name, parameters)} of every function declared in `text` at namespace or class scope, outside
    `detail_`; scope "" is the global one, "cerastes" the namespace, "cerastes::seq" the class."""
    code = re.sub(r"(?m)^[ \t]*#.*$", "", stripped(text))
    tokens = re.findall(r"[A-Za-z_]\w*|::|\.\.\.|\"\"|\S", code)
    found, scopes, chunk, i = set(), [], [], 0
    while i < len(tokens):
        token = tokens[i]
        scope = "::".join(s for s in scopes if s)
        if token == "(":
            end = _skip_group(tokens, i)
            chunk += tokens[i:end]
            i = end
            continue
        if token == "{":
            words = chunk
            if words[:1] == ["template"] and len(words) > 1 and words[1] == "<":
                words = words[_skip_group(words, 1):]
            if words[:1] == ["namespace"]:
                scopes.append("::".join(words[1:]).replace("::::::", "::"))
            elif words[:1] == ["extern"]:
                scopes.append("")
            elif words[:1] in (["class"], ["struct"]) and "(" not in words:
                scopes.append(words[1])
            else:
                function = _function_of(chunk)
                if function and "detail_" not in scope.split("::"):
                    found.add((scope, *function))
                i = _skip_group(tokens, i)
                chunk = []
                continue
            chunk = []
        elif token == "}":
            if scopes:
                scopes.pop()
            chunk = []
        elif token == ";":
            function = _function_of(chunk)
            if function and "detail_" not in scope.split("::"):
                found.add((scope, *function))
            chunk = []
        else:
            chunk.append(token)
        i += 1
    return found


def offered_part(header: str) -> str:
    """The part of cerastes.h that the opt-in replaces: from the `#else` of the include of cerastes_run.h to its `#endif`."""
    lines = header.split("\n")
    include = next((i for i, line in enumerate(lines) if re.match(r'\s*#\s*include\s+"cerastes_run\.h"', line)), None)
    if include is None:
        raise AssertionError('cerastes.h does not include "cerastes_run.h"')
    depth, start = 0, None
    for i in range(include + 1, len(lines)):
        if re.match(r"\s*#\s*if", lines[i]):
            depth += 1
        elif re.match(r"\s*#\s*else\b", lines[i]) and depth == 0:
            start = i + 1
        elif re.match(r"\s*#\s*endif\b", lines[i]):
            if depth == 0:
                if start is None:
                    break
                return "\n".join(lines[start:i])
            depth -= 1
    raise AssertionError('the include of "cerastes_run.h" has no `#else` branch')


def header_problems(header: str, run_header: str) -> list:
    """What cerastes.h offers to users and cerastes_run.h lacks."""
    offered = offered_part(header)
    have_macros = macro_names(run_header)
    declared = declarations(run_header)
    problems = []
    for name in sorted(macro_names(offered)):
        if name.startswith(("CERASTES_", "cerastes_")) and not name.endswith("_") and name not in have_macros:
            problems.append(f"the macro {name}")
    for scope, name, arity in sorted(declarations(offered)):
        if name.endswith("_") or name.startswith("~") or (scope, name) in NOT_OFFERED:
            continue
        if scope == "":
            if not (name in have_macros or any(s == "" and n == name for s, n, _ in declared)):
                problems.append(f"the function {name}")
        elif (scope, name, arity) not in declared:
            problems.append(f"{scope}::{name} with {arity} parameters")
    return problems


class HeaderParserTests(unittest.TestCase):
    def test_declarations_are_read(self):
        text = textwrap.dedent("""\
            extern "C" {
            bool f(...) noexcept;  // g(int);
            }
            namespace cerastes { namespace detail_ { bool hidden(int); }
            template <class T> bool owns(const T& place) noexcept;
            template <class T, class U> requires(sizeof(T) > 1) void h(T, U) noexcept { x(1); }
            template <class T>
            class seq {
              public:
                seq() noexcept;
                explicit seq(T, T) noexcept { }
                decltype(sizeof 0) size() const noexcept;
                bool operator==(seq) const noexcept = delete("write (x)");
                using y = T (*)(int);
            };
            }
            """)
        self.assertEqual(declarations(text), {
            ("", "f", 1), ("cerastes", "owns", 1), ("cerastes", "h", 2), ("cerastes::seq", "seq", 0),
            ("cerastes::seq", "seq", 2), ("cerastes::seq", "size", 0), ("cerastes::seq", "operator==", 1)})

    def test_the_names_of_cerastes_h_are_found(self):
        offered = offered_part(HEADER.read_text(encoding="utf-8"))
        names = {(s, n) for s, n, _ in declarations(offered)}
        for wanted in (("", "cerastes_owns"), ("", "cerastes_strlen"), ("", "cerastes_forall"), ("cerastes", "owns"),
                       ("cerastes", "reads_range"), ("cerastes", "old"), ("cerastes", "owns_block"),
                       ("cerastes::seq", "size"), ("cerastes::seq", "operator+"), ("cerastes::seq", "operator[]"),
                       ("cerastes::seq", "c_seq"), ("cerastes::seq", "subseq"), ("cerastes::seq", "seq")):
            self.assertIn(wanted, names)
        self.assertIn(("cerastes", "owns_block", 2), declarations(offered))
        macros = macro_names(offered)
        for wanted in ("CERASTES_REQUIRES", "CERASTES_GHOST", "CERASTES_LEMMA", "cerastes_old", "cerastes_seq",
                       "cerastes_seq_at", "cerastes_unfolding"):
            self.assertIn(wanted, macros)


class TwoHeadersTests(unittest.TestCase):
    def setUp(self):
        self.header = HEADER.read_text(encoding="utf-8")
        self.run_header = RUN_HEADER.read_text(encoding="utf-8")

    def test_everything_cerastes_h_offers_is_in_cerastes_run_h(self):
        self.assertEqual(header_problems(self.header, self.run_header), [])

    def test_a_removed_name_is_found(self):
        for name in ("CERASTES_CHECK", "CERASTES_ENSURES", "cerastes_owns", "cerastes_seq_take", "cerastes_old_value"):
            with self.subTest(name):
                broken = re.sub(rf"(?m)^([ \t]*#[ \t]*define[ \t]+){name}\b", rf"\g<1>{name}_gone_", self.run_header)
                self.assertNotEqual(broken, self.run_header, f"{name} is not a macro of cerastes_run.h")
                self.assertIn(f"the macro {name}" if name in macro_names(offered_part(self.header)) else f"the function {name}",
                              header_problems(self.header, broken))

    def test_a_removed_member_is_found(self):
        broken = re.sub(r"\bsubseq\b", "subseq_gone_", self.run_header)
        self.assertTrue(any("cerastes::seq::subseq" in p for p in header_problems(self.header, broken)))

    def added(self, line: str) -> list:
        """The problems after `line` is added to the replaced part of a copy of cerastes.h."""
        offered = offered_part(self.header)
        self.assertEqual(self.header.count(offered), 1)
        return header_problems(self.header.replace(offered, offered + "\n" + line), self.run_header)

    def test_an_added_name_is_found(self):
        self.assertEqual(self.added("#define CERASTES_NEW(x)"), ["the macro CERASTES_NEW"])
        self.assertEqual(self.added("#define cerastes_new(x) (x)"), ["the macro cerastes_new"])
        self.assertEqual(self.added("bool cerastes_newer(...) noexcept;"), ["the function cerastes_newer"])
        self.assertEqual(self.added("namespace cerastes { template <class T> bool newest(T) noexcept; }"),
                         ["cerastes::newest with 1 parameters"])
        self.assertEqual(self.added("namespace cerastes { template <class T> bool owns(T, T) noexcept; }"),
                         ["cerastes::owns with 2 parameters"])

    def test_the_include_of_the_second_header_is_required(self):
        with self.assertRaises(AssertionError):
            header_problems(self.header.replace('include "cerastes_run.h"', 'include "other.h"'), self.run_header)


# ---------------------------------------------------------------------------
# The second header cannot be included by name
# ---------------------------------------------------------------------------

class DirectIncludeTests(Fake):
    """An `#error` is catastrophic to the front end, which the harness always fails, so these two pins are not tests under
    tests/ (record 0008, "Amended by S17", item 2)."""

    def verify(self, *lines: str) -> "subprocess.CompletedProcess":
        env = rc.rt.load_env()
        program = env.get("CERASTES_VERIFY")
        if not program or not Path(program).is_file():
            if os.environ.get("CERASTES_REQUIRE_E2E") == "1":
                self.fail("CERASTES_REQUIRE_E2E=1 and there is no built cerastes")
            self.skipTest("cerastes is not built")
        source = self.tmp / "direct.cpp"
        source.write_text("\n".join(lines) + "\nint half(int x);\n", encoding="utf-8")
        return subprocess.run([program, "verify", str(source), "--std=c++20"], cwd=ROOT, env=env, capture_output=True,
                              text=True, timeout=600)

    def test_by_name_alone(self):
        done = self.verify("#include <cerastes_run.h>")
        self.assertEqual(done.returncode, 2, done.stdout + done.stderr)
        self.assertIn("cerastes_run.h is not a header to include", done.stderr)

    def test_after_cerastes_h(self):
        done = self.verify("#include <cerastes.h>", "#include <cerastes_run.h>")
        self.assertEqual(done.returncode, 2, done.stdout + done.stderr)
        self.assertIn("the cerastes front end must not read the run-time forms", done.stderr)


# ---------------------------------------------------------------------------
# The second header is a system header: no warning of its own, and a violation names the macro
# ---------------------------------------------------------------------------

# Every macro, function and member that the header offers (`unused_names` holds it to that), and every operator on a value
# that is not known.  It builds without a warning and runs to its end at both levels.
ALL_USES = r"""#include <cerastes.h>

struct node {
    node* next;
    int value;
};

CERASTES_PREDICATE bool small_node(const node* p)
{
    return p == nullptr || p->value < 10;
}

CERASTES_PURE int same(const int v)
    CERASTES_REQUIRES(v == v)
    CERASTES_DECREASES(v)
{
    return v;
}

CERASTES_PURE int total(const cerastes_seq(int) s, const int n)
    CERASTES_DECREASES(n)
{
    return n > 0 ? cerastes_seq_at(s, 0) + total(cerastes_seq_drop(s, 1), n - 1) : 0;
}

CERASTES_LEMMA(void same_is_same(int v) CERASTES_ENSURES(same(v) == v) {})

struct owner {
    CERASTES_OWNING int* one;
    CERASTES_OWNING_N(4) int* four;
};

void fill(CERASTES_UNINIT int* const out, CERASTES_REF_TO_UNINIT int*& ref, CERASTES_MUST_INIT int* const must)
    CERASTES_NOT_INVALIDATING CERASTES_PRE(out != nullptr && must != nullptr)
    CERASTES_POST(*out == 0)
{
    *out = 0;
    *must = 0;
    ref = out;
}

// the atoms of the C spelling, over a place and over a pointer
int atoms(int* const p, const char* const s, const node* const n)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads(n->value) && cerastes_live(p) && cerastes_owns_block(p))
    CERASTES_REQUIRES(cerastes_owns_vlibc_block(p) && cerastes_zeroed(p, sizeof(int)) && cerastes_owns_range(p, 1))
    CERASTES_REQUIRES(cerastes_reads_range(p, 1) && cerastes_string(s) && cerastes_owns_string(s))
    CERASTES_REQUIRES(cerastes_strlen(s) < 100U && cerastes_forall([](int i) { return i == i; }, p[0]))
    CERASTES_ENSURES(r, r == 0 && cerastes_owns(*p) && cerastes_reads(n->value) && cerastes_live(p))
{
    return cerastes_unfolding(small_node(n), 0);
}

// the C++ spelling, on values and on unknowns
int cpp_atoms(int* const p, char* const s, const int count)
    CERASTES_REQUIRES(cerastes::owns(*p) && cerastes::reads(*p) && cerastes::live(p) && cerastes::owns_block(p))
    CERASTES_REQUIRES(cerastes::owns_block(p, sizeof(int)) && cerastes::owns_range(p, sizeof(int)))
    CERASTES_REQUIRES(cerastes::reads_range(p, sizeof(int)) && cerastes::string(s) && cerastes::owns_string(s))
    CERASTES_REQUIRES(cerastes::strlen(s) < 100U && count >= 0)
    CERASTES_ENSURES(cerastes::live(cerastes_old(p)) && cerastes::owns_block(cerastes_old(p)))
    CERASTES_ENSURES(cerastes::owns_range(p, cerastes_old(sizeof(int))) && cerastes::owns_range(cerastes_old(p), sizeof(int)))
    CERASTES_ENSURES(cerastes::reads_range(p, cerastes_old(sizeof(int))) && cerastes::reads_range(cerastes_old(p), sizeof(int)))
    CERASTES_ENSURES(cerastes::string(cerastes_old(s)) && cerastes::owns_string(cerastes_old(s)))
    CERASTES_ENSURES(cerastes::strlen(cerastes_old(s)) == cerastes_strlen(cerastes_old(s)))
    CERASTES_ENSURES(cerastes_live(cerastes_old(p)) && cerastes_owns_range(cerastes_old(p), count))
    CERASTES_ENSURES(cerastes_owns(*cerastes_old(p)) && cerastes_reads(cerastes_old(p)[0]))
{
    return count;
}

// every operator of a value that is not known, on either side
void unknowns(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES((cerastes_old(*p) + 1) == 1 || (1 - cerastes_old(*p)) == (cerastes_old(*p) - cerastes_old(*p)))
    CERASTES_ENSURES((cerastes_old(*p) * 2) != 0 || (2 / cerastes_old(*p)) < (cerastes_old(*p) % cerastes_old(*p)))
    CERASTES_ENSURES((cerastes_old(*p) & 1) > 0 || (1 | cerastes_old(*p)) <= (cerastes_old(*p) ^ cerastes_old(*p)))
    CERASTES_ENSURES((cerastes_old(*p) << 1) >= 0 || (1 >> cerastes_old(*p)) == 0)
    CERASTES_ENSURES((cerastes_old(*p) <=> 0) == 0 || (0 <=> cerastes_old(*p)) == 0)
    CERASTES_ENSURES(!cerastes_old(*p) || -cerastes_old(*p) == +cerastes_old(*p) || ~cerastes_old(*p) == 0)
    CERASTES_ENSURES(cerastes_old(p)[0] == 0 || *cerastes_old(p) == cerastes_old_value(*p))
{
}

// ghost sequences in both spellings, with values and with unknowns
void sequences(const int n)
    CERASTES_REQUIRES(cerastes_seq_len(cerastes_seq_of(int, n)) == 0U)
    CERASTES_REQUIRES(total(cerastes_seq_empty(int), 0) == 0)
    CERASTES_REQUIRES(cerastes_seq_len(cerastes_seq_concat(cerastes_seq_empty(int), cerastes_seq_take(cerastes_seq_of(int, 1), 1))) == 0U)
    CERASTES_ENSURES(cerastes_seq_at(cerastes_seq_of(int, n), 0) == 0)
    CERASTES_ENSURES(cerastes_seq_len(cerastes_seq_concat(cerastes_old(cerastes_seq_empty(int)), cerastes_seq_empty(int))) == 0U)
    CERASTES_ENSURES(cerastes_seq_len(cerastes_seq_concat(cerastes_seq_empty(int), cerastes_old(cerastes_seq_empty(int)))) == 0U)
    CERASTES_ENSURES(cerastes_seq_at(cerastes_old(cerastes_seq_empty(int)), cerastes_old(n)) == 0)
    CERASTES_ENSURES(cerastes_seq_len(cerastes_seq_take(cerastes_old(cerastes_seq_empty(int)), 1)) == 0U)
{
}

int cpp_sequences(const int n)
    CERASTES_REQUIRES(cerastes::seq<int>().size() == 0U && cerastes::seq<int>(n, n).empty())
    CERASTES_REQUIRES(cerastes::seq<int>(cerastes_old(n)).size() == 0U)
    CERASTES_REQUIRES(cerastes::seq<int>(cerastes_seq_of(int, n)).c_seq() == nullptr)
    CERASTES_ENSURES(r, r == n && cerastes::seq<int>(n)[0] == 0 && cerastes::seq<int>(n)[cerastes_old(n)] == 0)
    CERASTES_ENSURES(cerastes::seq<int>(n).front() == cerastes::seq<int>(n).back())
    CERASTES_ENSURES(cerastes::seq<int>(n).first(1).size() == cerastes::seq<int>(n).first(cerastes_old(n)).size())
    CERASTES_ENSURES(cerastes::seq<int>(n).last(1).size() == cerastes::seq<int>(n).last(cerastes_old(n)).size())
    CERASTES_ENSURES(cerastes::seq<int>(n).subseq(1).size() == cerastes::seq<int>(n).subseq(cerastes_old(n)).size())
    CERASTES_ENSURES(cerastes::seq<int>(n).subseq(0, 1).size() == cerastes::seq<int>(n).subseq(cerastes_old(n), 1).size())
    CERASTES_ENSURES((cerastes::seq<int>(n) + cerastes::seq<int>(n)) == cerastes::seq<int>(n))
{
    cerastes::seq<int> first(n);
    cerastes::seq<int> copy(first);
    copy = first;
    return n;
}

int main()
{
    int value = 0;
    int other = 1;
    int* ref = nullptr;
    char text[2] = "a";
    node one {nullptr, 1};
    fill(&value, ref, &other);
    CERASTES_GHOST(int ghost = 1;)
    CERASTES_FOLD(small_node(&one));
    CERASTES_UNFOLD(small_node(&one));
    CERASTES_KEEPS(value >= 0, cerastes_whole(value) >= 0)
    CERASTES_INVARIANT(value >= 0)
    while (value < 0) {
        ++value;
    }
    unknowns(&value);
    sequences(1);
    CERASTES_CHECK(small_node(&one) && same(1) == 1);
    CERASTES_CHECK(total(cerastes_seq_empty(int), 0) == 0);
    return atoms(&value, text, &one) + cpp_atoms(&value, text, 0) + cpp_sequences(0) + (ref == nullptr ? 1 : 0);
}
"""

# declared by cerastes.h and deleted under the opt-in, so a program that builds cannot use it
DELETED = {("cerastes", "old")}


def unused_names(header: str, program: str) -> list:
    """The macros, functions and members that cerastes.h offers and `program` does not use (operators are not looked for)."""
    offered = offered_part(header)
    used = stripped(program)
    patterns = {name: rf"\b{name}\b" for name in macro_names(offered)
                if name.startswith(("CERASTES_", "cerastes_")) and not name.endswith("_")}
    for scope, name, _ in declarations(offered):
        if name.endswith("_") or name.startswith(("~", "operator")) or (scope, name) in NOT_OFFERED or (scope, name) in DELETED:
            continue
        qualified = f"{scope}::{name}" if scope else name
        if scope == "cerastes::seq":
            patterns[qualified] = r"\bcerastes::seq<" if name == "seq" else rf"\.{name}\("
        else:
            patterns[qualified] = rf"\b{qualified}\b"
    return sorted(name for name, pattern in patterns.items() if not re.search(pattern, used))


# one warning each, planted in a copy of cerastes_run.h
PLANT_AFTER = "inline constinit thread_local bool mark_flag_ {false};\n"
PLANTS = {"unused-variable": "inline void planted_() { int planted_unused_ {1}; }\n",
          "sign-compare": "inline bool planted_(int a, unsigned b) { return a < b; }\n"}
SYSTEM_PRAGMA = "#pragma GCC system_header\n"

# one stop of each kind: (program, level, line of the macro, the macro)
STOPS = {
    "pre": ("""#include <cerastes.h>
static int f(const int n)
    CERASTES_REQUIRES(n > 0)
{
    return n;
}
int main() { return f(0); }
""", 1, 3, "CERASTES_REQUIRES"),
    "post": ("""#include <cerastes.h>
static int f(const int n)
    CERASTES_ENSURES(r, r > 0)
{
    return n;
}
int main() { return f(0); }
""", 2, 3, "CERASTES_ENSURES"),
    "assert": ("""#include <cerastes.h>
static int f(const int n)
{
    CERASTES_CHECK(n > 0);
    return n;
}
int main() { return f(0); }
""", 1, 4, "CERASTES_CHECK"),
}


def violation_text_problems(stderr: str, kind: str, line: int, macro: str) -> list:
    """The stop is of this kind and line, and the text after the line is the macro's name: nothing of its expansion."""
    found = rc._VIOLATION_RE.match(stderr)
    if found is None:
        return [f"not the violation text: {stderr}"]
    problems = []
    if found.group("kind") != kind or int(found.group("line")) != line:
        problems.append(f"a {found.group('kind')} violation at line {found.group('line')}, expected {kind} at {line}")
    if found.group("text") != macro:
        problems.append(f"after the line stands `{found.group('text')}`, not the macro's name `{macro}`")
    return problems


PAGE = ROOT / "doc" / "modules" / "ROOT" / "pages" / "ordinary-compilers.adoc"
PAGE_EXAMPLE = "run_contracts_stop.cpp"


def page_problems(page: str, stderr: str) -> list:
    """The page quotes one violation, and it is line for line what the example prints."""
    quoted = [block for block in re.findall(r"(?m)^\[source,text\]\n----\n((?:(?!----$).*\n)*?)----$", page)
              if block.startswith("contract violation")]
    if len(quoted) != 1:
        return [f"the page quotes {len(quoted)} violations, expected one"]
    if quoted[0] != stderr:
        return [f"the page quotes\n{quoted[0]}and the program prints\n{stderr}"]
    return []


def page_error(page: str) -> "tuple[list, str]":
    """(problems, the block): the one compile error of `push.cpp` that the page quotes."""
    quoted = [block for block in re.findall(r"(?m)^\[source,text\]\n----\n((?:(?!----$).*\n)*?)----$", page)
              if block.startswith("push.cpp:")]
    if len(quoted) != 1:
        return [f"the page quotes {len(quoted)} errors of push.cpp, expected one"], ""
    return [], quoted[0]


def page_error_problems(page: str, stderr: str) -> list:
    """The quoted lines are those of the compiler's first error, line for line."""
    problems, quoted = page_error(page)
    if problems:
        return problems
    lines = stderr.splitlines(keepends=True)
    first = next((i for i, line in enumerate(lines) if line.startswith("push.cpp:")), len(lines))
    printed = "".join(lines[first:first + len(quoted.splitlines())])
    return [] if printed == quoted else [f"the page quotes\n{quoted}and the compiler prints\n{printed}"]


class RealCompiler(Fake):
    """The lane's own compiler, skipped only where the lane itself does not run."""

    def setUp(self):
        super().setUp()
        rc.limit_core_dumps()
        env = rc.rt.load_env()
        cxx = rc.find_compiler(None, env)
        reason = rc.availability(False, cxx, self.tmp)
        if reason is None and sys.platform == "darwin" and rc.canary(rc.Lane(cxx, env, self.tmp)):
            reason = f"the canary does not behave with {cxx}"
        if reason is not None:
            self.skipTest(f"contracts that run are not available: {reason}")
        self.lane = rc.Lane(cxx, env, self.tmp)
        self.include = Path(env.get("CERASTES_INCLUDE_DIR") or ROOT / "include")

    def use_copy_of_the_headers(self, *edits: "tuple[str, str]") -> None:
        """Later builds read a copy of the two headers, cerastes_run.h with each `(old, new)` of `edits` made."""
        directory = self.lane.fresh()
        (directory / "cerastes.h").write_text((self.include / "cerastes.h").read_text(encoding="utf-8"), encoding="utf-8")
        run_header = (self.include / "cerastes_run.h").read_text(encoding="utf-8")
        for old, new in edits:
            self.assertEqual(run_header.count(old), 1, old)
            run_header = run_header.replace(old, new)
        (directory / "cerastes_run.h").write_text(run_header, encoding="utf-8")
        self.lane.includes = ["-I", str(directory)]

    def build(self, text: str, level: int, opt: str, extra: "list | None" = None):
        source = self.lane.fresh() / "program.cpp"
        source.write_text(text, encoding="utf-8")
        done, binary = self.lane.build(source, level, opt, extra=extra)
        self.assertIsNotNone(done, "the compiler did not finish in time")
        return done, binary

    def ran(self, binary: Path) -> "subprocess.CompletedProcess":
        done = rc.run([binary], rc.RUN_TIMEOUT_S, cwd=binary.parent)
        self.assertIsNotNone(done, "the program did not finish in time")
        return done


class HeaderWarningTests(RealCompiler):
    """`#pragma GCC system_header` hides the header's own warnings from users, so they are looked for here.  GCC gives some
    (an unused variable) in a system header not even under `-Wsystem-headers`, so a copy without the pragma is built too."""

    def test_the_program_uses_every_name(self):
        self.assertEqual(unused_names(HEADER.read_text(encoding="utf-8"), ALL_USES), [])

    def test_a_name_left_out_is_found(self):
        header = HEADER.read_text(encoding="utf-8")
        for name, written in (("cerastes_zeroed", "cerastes_zeroed"), ("CERASTES_GHOST", "CERASTES_GHOST"),
                              ("cerastes::owns_block", "cerastes::owns_block"), ("cerastes::seq::subseq", ".subseq(")):
            with self.subTest(name):
                self.assertIn(name, unused_names(header, ALL_USES.replace(written, "gone_(")))

    def no_warning(self):
        for level in rc.REQUIRED_LEVELS:
            for opt in rc.OPTS:
                with self.subTest(level=level, opt=opt):
                    done, binary = self.build(ALL_USES, level, opt, ["-Wsystem-headers"])
                    self.assertEqual((done.returncode, done.stderr), (0, ""))
                    ran = self.ran(binary)
                    self.assertEqual((ran.returncode, ran.stdout + ran.stderr), (0, ""))

    def test_the_header_has_no_warning(self):
        self.no_warning()

    def test_the_header_has_no_warning_without_the_pragma(self):
        self.use_copy_of_the_headers((SYSTEM_PRAGMA, ""))
        self.no_warning()

    def test_a_planted_warning_is_reported(self):
        for warning, planted in PLANTS.items():
            with self.subTest(warning):
                self.use_copy_of_the_headers((SYSTEM_PRAGMA, ""), (PLANT_AFTER, PLANT_AFTER + planted))
                done, _ = self.build(ALL_USES, 1, "-O0", ["-Wsystem-headers"])
                self.assertNotEqual(done.returncode, 0)
                self.assertIn(f"-Werror={warning}", done.stderr)


class ViolationTextTests(RealCompiler):
    """What the page says of a violation: it names the macro, with `-I` too."""

    def stop(self, name: str, opt: str) -> list:
        text, level, line, macro = STOPS[name]
        done, binary = self.build(text, level, opt)
        self.assertEqual(done.returncode, 0, done.stderr)
        return violation_text_problems(self.ran(binary).stderr, name, line, macro)

    def test_each_kind_names_the_macro(self):
        self.assertIn("-I", self.lane.includes)
        for name in STOPS:
            for opt in rc.OPTS:
                with self.subTest(name, opt=opt):
                    self.assertEqual(self.stop(name, opt), [])

    def test_without_the_pragma_the_expansion_is_found(self):
        self.use_copy_of_the_headers((SYSTEM_PRAGMA, ""))
        for name in STOPS:
            with self.subTest(name):
                problems = self.stop(name, "-O0")
                self.assertEqual(len(problems), 1, problems)
                self.assertIn("__VA_ARGS__", problems[0])

    def page_run(self, opt: str) -> str:
        """The stderr of the page's example, built as a user would: in its directory, by its bare name."""
        directory = ROOT / rc.EXAMPLE_DIR
        binary = self.lane.fresh() / "program"
        command = rc.compile_command(self.lane.cxx, Path(PAGE_EXAMPLE), binary, 1, opt, None, self.lane.includes)
        done = rc.run(command, rc.COMPILE_TIMEOUT_S, cwd=directory)
        self.assertEqual((done.returncode, done.stderr), (0, ""))
        return self.ran(binary).stderr

    def test_the_page_quotes_what_the_example_prints(self):
        page = PAGE.read_text(encoding="utf-8")
        for opt in rc.OPTS:
            with self.subTest(opt):
                self.assertEqual(page_problems(page, self.page_run(opt)), [])

    def test_a_changed_quotation_is_found(self):
        page = PAGE.read_text(encoding="utf-8")
        printed = self.page_run("-O0")
        line = re.search(rf"{re.escape(PAGE_EXAMPLE)}:(\d+): ", printed).group(1)
        for name, old, new in (("line", f"{PAGE_EXAMPLE}:{line}:", f"{PAGE_EXAMPLE}:{int(line) + 1}:"),
                               ("text", ": CERASTES_REQUIRES\n", ": CERASTES_PRE\n"),
                               ("kind", "[assertion_kind: pre,", "[assertion_kind: post,"),
                               ("last line", "terminate called without an active exception\n", ""),
                               ("no block", "[source,text]\n----\ncontract", "[source,sh]\n----\ncontract")):
            with self.subTest(name):
                self.assertIn(old, page)
                self.assertNotEqual(page_problems(page.replace(old, new), printed), [])

    def push_error(self) -> str:
        """The stderr of the program the page's second quotation is of, at level 2: the line it shows, an include, a body."""
        problems, quoted = page_error(PAGE.read_text(encoding="utf-8"))
        self.assertEqual(problems, [])
        line = re.search(r"(?m)^ +2 \| (.*)$", quoted)
        self.assertIsNotNone(line, quoted)
        directory = self.lane.fresh()
        (directory / "push.cpp").write_text(f"#include <cerastes.h>\n{line[1]}\n{{ *top = 1; return *top; }}\n", encoding="utf-8")
        command = rc.compile_command(self.lane.cxx, Path("push.cpp"), directory / "program", 2, "-O0", None, self.lane.includes,
                                     ["-c"])
        done = rc.run(command, rc.COMPILE_TIMEOUT_S, cwd=directory)
        self.assertNotEqual(done.returncode, 0, "the program of the page compiles")
        return done.stderr

    def test_the_page_quotes_the_compile_error(self):
        self.assertEqual(page_error_problems(PAGE.read_text(encoding="utf-8"), self.push_error()), [])

    def test_a_changed_quotation_of_the_error_is_found(self):
        page = PAGE.read_text(encoding="utf-8")
        printed = self.push_error()
        for name, old, new in (("column", "push.cpp:2:91:", "push.cpp:2:90:"),
                               ("message", "used in a postcondition must be const\n    2 |", "must be const\n    2 |"),
                               ("caret", " ^~~\n----", "^~~\n----"),
                               ("no block", "[source,text]\n----\npush.cpp", "[source,sh]\n----\npush.cpp")):
            with self.subTest(name):
                self.assertIn(old, page)
                self.assertNotEqual(page_error_problems(page.replace(old, new), printed), [])


# ---------------------------------------------------------------------------
# The second header's names: a user's macro must not reach into it
# ---------------------------------------------------------------------------

KEYWORDS = frozenset("""alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t char16_t char32_t class
compl concept const consteval constexpr constinit const_cast continue contract_assert co_await co_return co_yield decltype default
defined delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable
namespace new noexcept not not_eq nullptr operator or or_eq private protected public register reinterpret_cast requires return
short signed sizeof static static_assert static_cast struct switch template this thread_local throw true try typedef typeid
typename union unsigned using virtual void volatile wchar_t while xor xor_eq""".split())
# the contextual keywords the header exists to emit, and the words of its pragma, which is not macro-expanded
NAMED_WORDS = frozenset(("pre", "post", "GCC", "system_header"))


def replaceable_names(header: str) -> set:
    """The identifiers that a user's macro of that name would replace: not a directive's name, and not a parameter of one of
    the header's own macros, in its definition."""
    names = set()
    for line in stripped(header).split("\n"):
        line = re.sub(r"\b[0-9][\w.']*", " ", line)
        parameters = set()
        directive = re.match(r"[ \t]*#[ \t]*(\w+)(.*)", line)
        if directive is not None:
            line = directive.group(2)
            if directive.group(1) == "define":
                macro = re.match(r"[ \t]*(\w+)(?:\(([^)]*)\))?(.*)", line)
                names.add(macro.group(1))
                parameters = set(NAME_RE.findall(macro.group(2) or ""))
                line = macro.group(3)
        names |= set(NAME_RE.findall(line)) - parameters
    return names


def _holds(directive: str, rest: str, defined: dict) -> bool:
    """Whether an `#if`, `#ifdef` or `#ifndef` condition holds, with the macros of `defined` and no attribute of cerastes."""
    if directive != "if":
        return (rest.split()[0] in defined) == (directive == "ifdef")
    text = re.sub(r"\bdefined\b\s*(\(\s*(\w+)\s*\)|(\w+))", lambda m: " 1 " if (m[2] or m[3]) in defined else " 0 ", rest)
    text = re.sub(r"\b__has(_c|_cpp)?_attribute\s*\([^)]*\)", " 0 ", text)
    text = text.replace("&&", " and ").replace("||", " or ")
    text = re.sub(r"!(?!=)", " not ", text)
    text = re.sub(r"\b([0-9]+)[uUlL]*\b", r"\1", text)
    text = re.sub(r"\b(?!(?:and|or|not)\b)[A-Za-z_]\w*", lambda m: str(defined.get(m[0], 0)), text)
    if not re.fullmatch(r"(?:[0-9 \t()<>=!]|and|or|not)+", text):
        raise AssertionError(f"a condition this reader cannot evaluate: {rest}")
    return bool(eval(text.strip()))


def ordinary_reading(header: str) -> str:
    """The lines of cerastes.h that an ordinary C++26 compiler reads without the opt-in: not the branch with the attributes,
    not the branches for C."""
    defined = {"__cplusplus": 202400, "__has_cpp_attribute": 1}
    read, frames = [], []
    for line in stripped(header).split("\n"):
        found = re.match(r"[ \t]*#[ \t]*(\w+)[ \t]*(.*)", line)
        directive, rest = found.groups() if found else ("", "")
        active = all(taking for taking, _ in frames)
        if directive in ("if", "ifdef", "ifndef"):
            taking = active and _holds(directive, rest, defined)
            frames.append([taking, taking or not active])
        elif directive in ("elif", "else"):
            frame = frames[-1]
            frame[0] = not frame[1] and (directive == "else" or _holds("if", rest, defined))
            frame[1] = frame[1] or frame[0]
        elif directive == "endif":
            frames.pop()
        elif active:
            if directive == "define":
                name, value = re.match(r"(\w+)(.*)", rest).groups()
                defined[name] = int(value) if value.strip().isdigit() else 1
            read.append(line)
    assert not frames, "an #if without its #endif"
    return "\n".join(read)


def foreign_names(header: str, run_header: str) -> list:
    """The names of cerastes_run.h that could clash with a macro of a program which builds without the opt-in."""
    offered = replaceable_names(ordinary_reading(header))
    return sorted(name for name in replaceable_names(run_header)
                  if not (name in KEYWORDS or name in offered or "cerastes" in name or "CERASTES" in name
                          or name.endswith("_") or name.startswith("__") or name in NAMED_WORDS))


class NameTests(unittest.TestCase):
    def setUp(self):
        self.header = HEADER.read_text(encoding="utf-8")
        self.run_header = RUN_HEADER.read_text(encoding="utf-8")

    def test_no_name_of_cerastes_run_h_is_a_programs_to_define(self):
        self.assertEqual(foreign_names(self.header, self.run_header), [])

    def test_a_foreign_name_is_found(self):
        for name, old, new in (("N", "size_ N_", "size_ N"), ("address", "void* address_)", "void* address)"),
                               ("length", "size_ length_ {0U};", "size_ length {0U};"), ("gnu", "[[__gnu__::", "[[gnu::"),
                               # in cerastes.h only where an ordinary build does not read: the branch with the attributes
                               ("check", "void* address_)", "void* check)"), ("owning", "void* address_)", "void* owning)")):
            with self.subTest(name):
                self.assertIn(old, self.run_header)
                self.assertIn(name, foreign_names(self.header, self.run_header.replace(old, new, 1)))
        # `n` is in cerastes.h only as a parameter of its macros, so a program may define it
        for added, found in (("inline constexpr int n = 0;", ["n"]), ("#define CERASTES_X_(n) (n)", []),
                             ("#define CERASTES_X_(p) (p + q)", ["q"]), ("#define CERASTES_X_ \\\n    zork", ["zork"])):
            with self.subTest(added):
                self.assertEqual(foreign_names(self.header, self.run_header + "\n" + added + "\n"), found)

    def test_the_reading_takes_the_branches_of_an_ordinary_build(self):
        sample = "\n".join((
            "#ifndef G", "#define G",
            "#if defined(__cplusplus) && __has_cpp_attribute(cerastes::requires)", "#  define A_ 1", "#endif",
            "#ifdef A_", "int attribute;", "#else", "int ordinary;", "#endif",
            "#if __cplusplus >= 202002L", "int modern;", "#elif defined(X)", "int old;", "#else", "int older;", "#endif",
            "#if !defined(__cplusplus)", "#  ifdef __cplusplus", "int never;", "#  else", "int c;", "#  endif", "#endif",
            "#endif"))
        self.assertEqual(re.findall(r"int (\w+);", ordinary_reading(sample)), ["ordinary", "modern"])
        with self.assertRaises(AssertionError):
            ordinary_reading("#if 1 + 1\n#endif")


# the names that the template parameters had, and a program's own macros may have
MACRO_NAMES = ["-DN=10", "-DE=1", "-DI=1", "-DU=1", "-DA=1", "-DB=1", "-DC=1", "-DS=1"]


class UserMacroTests(RealCompiler):
    def test_the_reading_of_cerastes_h_is_the_compilers(self):
        source = self.lane.fresh() / "read.cpp"
        source.write_text("#include <cerastes.h>\n", encoding="utf-8")
        done = rc.run([self.lane.cxx, "-std=c++26", "-E", "-fdirectives-only", *self.lane.includes, source],
                      rc.COMPILE_TIMEOUT_S, cwd=source.parent)
        self.assertEqual((done.returncode, done.stderr), (0, ""))
        read, inside = [], False
        for line in done.stdout.split("\n"):
            marker = re.match(r'# [0-9]+ "(.*)"', line)
            if marker:
                inside = Path(marker[1]).name == "cerastes.h"
            elif inside:
                read.append(line)
        header = (self.include / "cerastes.h").read_text(encoding="utf-8")
        self.assertEqual(sorted(replaceable_names(ordinary_reading(header))), sorted(replaceable_names("\n".join(read))))

    def test_the_header_builds_beside_a_programs_macros(self):
        for level in rc.REQUIRED_LEVELS:
            with self.subTest(level=level):
                done, _ = self.build(ALL_USES, level, "-O0", MACRO_NAMES)
                self.assertEqual((done.returncode, done.stderr), (0, ""))

    def test_a_parameter_of_such_a_name_would_not_build(self):
        self.use_copy_of_the_headers(("size_ N_>\nstruct element_<T[N_]>", "size_ N>\nstruct element_<T[N]>"))
        done, _ = self.build(ALL_USES, 1, "-O0", MACRO_NAMES)
        self.assertNotEqual(done.returncode, 0)


# ---------------------------------------------------------------------------
# check.sh
# ---------------------------------------------------------------------------

CHECK_SH = ROOT / "scripts" / "check.sh"
STAGE = ['step "run-time contracts"', 'if runs "run-time contracts"; then', "python3 scripts/run_contracts.py", "fi"]


def stage_problems(text: str) -> list:
    """check.sh runs the lane, exactly as written here: no `|| true`, no `&`, no argument, no condition of its own."""
    lines = [line.strip() for line in text.split("\n") if line.strip() and not line.strip().startswith("#")]
    problems = []
    if not any(lines[i:i + len(STAGE)] == STAGE for i in range(len(lines))):
        problems.append("the stage `run-time contracts` must be exactly the pinned four lines")
    if sum("run_contracts" in line for line in lines) != 1:
        problems.append("exactly one active line of check.sh may run scripts/run_contracts.py")
    steps = [line for line in lines if line.startswith("step ")]
    if 'step "run-time contracts"' not in steps or 'step "walker oracle"' not in steps \
            or steps.index('step "run-time contracts"') != steps.index('step "walker oracle"') + 1:
        problems.append("the stage follows `walker oracle`")
    if "set -euo pipefail" not in lines:
        problems.append("check.sh must stop at a failing command")
    return problems


class CheckShTests(unittest.TestCase):
    def test_the_stage_is_in_check_sh(self):
        self.assertEqual(stage_problems(CHECK_SH.read_text(encoding="utf-8")), [])

    def test_a_weakened_stage_is_found(self):
        text = CHECK_SH.read_text(encoding="utf-8")
        run = "  python3 scripts/run_contracts.py\n"
        self.assertIn(run, text)
        for name, changed in {
                "removed": text.replace(run, "  :\n"),
                "commented": text.replace(run, "  # python3 scripts/run_contracts.py\n  :\n"),
                "or true": text.replace(run, run[:-1] + " || true\n"),
                "and true": text.replace(run, run[:-1] + "; true\n"),
                "in the background": text.replace(run, run[:-1] + " &\n"),
                "with a path": text.replace(run, run[:-1] + " tests/run_contracts/atoms\n"),
                "with a compiler": text.replace(run, run[:-1] + " --cxx true\n"),
                "under a condition": text.replace(run, "  if false; then\n" + run + "  fi\n"),
                "without the set": text.replace("set -euo pipefail", "set -uo pipefail")}.items():
            with self.subTest(name):
                self.assertNotEqual(stage_problems(changed), [], name)


if __name__ == "__main__":
    unittest.main()
