#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test of `cerastes verify --compiler=<program>` (record 0083 item 3).  What the harness does with the option and with
`// expect: driver-refused` is in scripts/test_run_tests.py.

The stand-in compilers of scripts/testdata/compiler_fixture answer what a compiler answers, right or with one thing wrong,
over the table of build/env.sh.  A refused row starts no prover.  An accepted one stops at the hook `silicon_timeout`,
except where the library that was chosen is asked for: that is a whole verification.  The classes that run the built
`cerastes` are skipped where build/env.sh or the binary is missing, unless CERASTES_REQUIRE_E2E=1, where they fail.

A class lists the runs that its tests judge in its `cases_*` methods, and starts them all when it is set up: the hook runs
in a pool of CERASTES_JOBS workers (the harness's default without it), 8 at most, whole verifications two at a time, and
the runs that measure time or look for processes one after another beside them, each with a `sleep` of its own to look
for.  The tests then judge what was kept."""

from __future__ import annotations

import concurrent.futures
import dataclasses
import itertools
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402

FIXTURES = rt.COMPILER_FIXTURE_DIR
HOOK = "--cerastes_verify_selftest=silicon_timeout"
HOOK_MESSAGE = "Silicon did not finish within 0 seconds"
ITEM = "decision 0083 item 3"
# what `sizeof(std::string_view::reverse_iterator)` is: the one number of these tests that says which library was read
SIZE = {"libstdc++": 8, "libc++": 16}
PROGRAM = """#include <string_view>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == {size})
{{
    return static_cast<int>(sizeof(std::string_view::reverse_iterator));
}}
"""
# the driver stops the program it asks after this
LIMIT_S = 10
RUN_TIMEOUT_S = 300
MOST_WORKERS = 8

# (fixture, the part of the refusal that names the reason), each over the default libstdc++ of the table
WRONG_ANSWERS = (
    ("wrong_sysroot", "reads the C headers from"),
    ("wrong_tail_extra", "reads the C headers from"),
    ("wrong_tail_order", "reads the C headers from"),
    ("wrong_tail_short", "reads the C headers from"),
    ("wrong_no_library", "lists no C++ library directory before its own headers"),
    ("wrong_no_own", "lists no directory that holds <stdarg.h>"),
    ("wrong_not_a_row", "which is no library of `cerastes --version`"),
    ("wrong_library_order", "which is no library of `cerastes --version`"),
    ("wrong_library_short", "which is no library of `cerastes --version`"),
    ("wrong_library_extra", "which is no library of `cerastes --version`"),
    ("wrong_missing_dir", "which does not exist"),
    ("wrong_no_cstddef", "which holds no <cstddef>"),
    ("wrong_release", "for the directories of libstdc++"),
    ("wrong_family", "for the directories of libstdc++"),
    ("wrong_both_macros", "defines both _GLIBCXX_RELEASE and _LIBCPP_VERSION"),
    ("wrong_no_macro", "defines neither _GLIBCXX_RELEASE nor _LIBCPP_VERSION"),
    ("wrong_version_text", "which is no number"),
    ("wrong_quote_entry", 'for #include "..." without being asked to'),
    ("wrong_no_list", "printed no header search list"),
    ("wrong_no_end", "printed no header search list"),
    ("wrong_stray_line", "printed no header search list"),
    ("wrong_two_lists", "printed more than one header search list"),
    ("wrong_flood", "printed more than 4 MiB"),
    ("wrong_debug", "defines _GLIBCXX_DEBUG:"),
    ("wrong_old_abi", "gives _GLIBCXX_USE_CXX11_ABI the value `0`"),
    ("wrong_framework_first", "framework directory"),
    ("wrong_framework_among", "framework directory"),
    ("wrong_missing_c_dir", "which does not exist"),
    ("wrong_release_twice", "defines _GLIBCXX_RELEASE twice"),
    ("wrong_abi_twice", "defines _GLIBCXX_USE_CXX11_ABI twice"),
    ("wrong_cr_out", "lines that end in a carriage return"),
    ("wrong_cr_err", "lines that end in a carriage return"),
    ("wrong_status_collect", "exited with status 1 (g++: fatal: the reason it failed)"),
    ("wrong_status", "exited with status 1 (g++: fatal error: no input files)"),
    ("wrong_signal", "was ended by signal 9"),
)
# record 0083 item 3 (b): a framework directory behind the last C directory is left out on macOS alone
if sys.platform != "darwin":
    WRONG_ANSWERS += (("gxx_framework", "framework directory"),)
# (the library, a switch of it, the value the library gives it or None for one that is undefined by default): record 0083
# item 6's closed list, pinned here apart from the driver's table and from <cerastes.h>
SWITCHES = (
    ("libstdc++", "_GLIBCXX_USE_CXX11_ABI", "1"),
    ("libstdc++", "_GLIBCXX_DEBUG", None),
    ("libstdc++", "_GLIBCXX_DEBUG_PEDANTIC", None),
    ("libstdc++", "_GLIBCXX_PARALLEL", None),
    ("libc++", "_LIBCPP_ABI_VERSION", "1"),
    ("libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS", None),
    ("libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING", None),
    ("libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR", None),
    ("libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY", None),
    ("libc++", "_LIBCPP_ABI_BOUNDED_UNIQUE_PTR", None),
    ("libc++", "_LIBCPP_ABI_OPTIMIZED_FUNCTION", None),
)
DEFINING = {"libstdc++": "gxx_defines", "libc++": "clangxx_defines"}
# these need no row of the table
WRONG_RUNS = (
    ("wrong_no_output", "printed no header search list"),
    ("wrong_endless", "printed more than 4 MiB"),
    ("wrong_endless_err", "printed more than 4 MiB"),
)


class FixtureListTests(unittest.TestCase):

    def test_every_fixture_is_run_by_this_suite(self):
        rows = {name for name, _ in WRONG_ANSWERS + WRONG_RUNS}
        rows |= {"clangxx_libcxx_like", "clangxx_ignores_stdlib", "gxx_like", "gxx_oldest_like", "gxx_framework", "gxx_chatty",
                 "gxx_unread", "gxx_holder", "wrong_m32", "wrong_sleeps", "gxx_defines", "clangxx_defines",
                 "wrong_libcxx_twice"}
        self.assertEqual({f.name for f in FIXTURES.iterdir() if f.is_file() and f.name != "_answer.py"}, rows)


@dataclasses.dataclass(frozen=True)
class Ask:
    """One `cerastes verify` run that a test judges."""

    words: tuple  # what stands behind the program
    program: str = "libstdc++"  # the library whose number the program claims, or "c": a C program
    env: tuple = ()  # (name, value) added to the environment
    cwd: str | None = None
    # "hook": no prover, in the pool; "prove": a whole verification; "alone": it measures time or looks for processes
    how: str = "hook"
    interrupt: bool = False  # SIGINT once the program that sleeps and its child are there


@dataclasses.dataclass
class Got:
    """What a run gave; `taken` seconds, and for a run that is alone the processes of the compiler that are `left` and,
    before an interrupt, those that had `started`."""

    returncode: int
    stdout: str
    stderr: str
    taken: float
    left: int = 0
    started: int = 0


def accept(name, *options, **ask):
    """An Ask of the fixture `name` that ends at the hook, or at a refusal."""
    return Ask((f"--compiler={FIXTURES / name}", *options, HOOK), **ask)


class BuiltCerastes(unittest.TestCase):
    """The base of the classes that run the built `cerastes`."""

    @classmethod
    def setUpClass(cls):
        cls.env = rt.load_env() if rt.env_sh_path().exists() else {}
        cerastes = cls.env.get("CERASTES_VERIFY", "")
        if not cerastes or not Path(cerastes).is_file():
            if os.environ.get("CERASTES_REQUIRE_E2E") == "1":
                raise AssertionError("build/env.sh or cerastes is missing: run scripts/bootstrap.sh")
            raise unittest.SkipTest("build/env.sh or cerastes is missing")
        cls.cerastes = cerastes
        cls.rows = rt.installed_libraries(cls.env)
        cls.tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.tmp.cleanup)
        cls.programs = {}
        for library, size in SIZE.items():
            cls.programs[library] = Path(cls.tmp.name) / f"size_{size}.cpp"
            cls.programs[library].write_text(PROGRAM.format(size=size))
        cls.programs["c"] = Path(cls.tmp.name) / "c.c"
        cls.programs["c"].write_text("int f(void) { return 0; }\n")
        cls.data = Path(cls.tmp.name) / "not_executable"
        cls.data.write_text("x\n")
        cls.marks = itertools.count()
        workers = min(MOST_WORKERS, rt.default_jobs())
        cls.pools = {}
        for how, count in (("hook", workers), ("prove", min(2, workers)), ("alone", 1)):
            cls.pools[how] = concurrent.futures.ThreadPoolExecutor(max_workers=count)
            # before the directory is removed: the cleanups run last first
            cls.addClassCleanup(cls.pools[how].shutdown, cancel_futures=True)
        cls.asked = {}
        for name in sorted(n for n in dir(cls) if n.startswith("cases_")):
            for case in getattr(cls, name)():
                for part in case:
                    if isinstance(part, Ask):
                        cls.start(part)

    @classmethod
    def start(cls, ask):
        if ask not in cls.asked:
            cls.asked[ask] = cls.pools[ask.how].submit(cls.run_ask, ask)
        return cls.asked[ask]

    def got(self, ask):
        return self.start(ask).result()

    @classmethod
    def mark(cls, seconds=60):
        """A duration for `sleep` that no other process has."""
        return f"{seconds}.{os.getpid()}{next(cls.marks):03d}{time.monotonic_ns() % 100000:05d}"

    @staticmethod
    def sleepers(mark):
        table = subprocess.run(["ps", "-A", "-o", "args="], capture_output=True, text=True, timeout=60, check=True).stdout
        return sum(1 for line in table.split("\n") if line.strip() == f"sleep {mark}")

    @classmethod
    def run_ask(cls, ask):
        cmd = [cls.cerastes, "verify", str(cls.programs[ask.program]), *ask.words]
        env = {**cls.env, **dict(ask.env)}
        mark = None
        if ask.how == "alone":
            mark = cls.mark()
            env["CERASTES_FIXTURE_SLEEP"] = mark
        started = 0
        start = time.monotonic()
        if ask.interrupt:
            with subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=env,
                                  cwd=ask.cwd or rt.ROOT) as proc:
                deadline = time.monotonic() + LIMIT_S - 2
                while (started := cls.sleepers(mark)) < 2 and time.monotonic() < deadline:
                    time.sleep(0.05)
                proc.send_signal(signal.SIGINT)
                out, err = proc.communicate(timeout=RUN_TIMEOUT_S)
            code = proc.returncode
        else:
            run = subprocess.run(cmd, capture_output=True, text=True, timeout=RUN_TIMEOUT_S, env=env,
                                 cwd=ask.cwd or rt.ROOT)
            code, out, err = run.returncode, run.stdout, run.stderr
        taken = time.monotonic() - start
        return Got(code, out, err, taken, 0 if mark is None else cls.sleepers(mark), started)

    def assert_refused(self, run, reason):
        self.assertEqual((run.returncode, run.stdout), (2, ""), run.stderr)
        lines = [l for l in run.stderr.split("\n") if l]
        self.assertEqual(len(lines), 1, run.stderr)
        self.assertTrue(lines[0].startswith("cerastes: error: "), lines[0])
        self.assertIn(reason, lines[0])
        self.assertIn(ITEM, lines[0])

    def assert_accepted(self, run):
        """The front end read the program and Silicon was about to start."""
        self.assertEqual((run.returncode, run.stdout), (3, ""), run.stderr)
        self.assertIn(HOOK_MESSAGE, run.stderr)
        self.assertNotIn("--compiler=", run.stderr)

    def assert_built_with(self, run, label):
        self.assertEqual(run.returncode, 0, run.stdout + run.stderr)
        self.assertIn(": verified (", run.stdout)
        self.assertTrue(run.stdout.rstrip().endswith(f"built with {label})"), run.stdout)

    @classmethod
    def label(cls, row):
        family = "libc++" if row == "libc++" else "libstdc++"
        return f"{family} {cls.env[rt.library_variable(row, 'MAJOR')]}"


class FixtureRefusalTests(BuiltCerastes):

    @classmethod
    def cases_wrong_answer(cls):
        return [(name, accept(name), reason) for name, reason in WRONG_ANSWERS] if "libstdc++" in cls.rows else []

    @classmethod
    def cases_switch(cls):
        def defining(library, key, value):
            return accept(DEFINING[library], env=((f"CERASTES_FIXTURE_{key}", value),))

        cases = []
        for library, name, default in SWITCHES:
            if library not in cls.rows:
                continue
            if default is None:
                # defined at all, whatever with: a value, none (`-D<name>=`), parameters, and 0
                cases += [(define, defining(library, "DEFINE", define), f"defines {name}:")
                          for define in (f"{name} 1", f"{name} ", f"{name} 0", f"{name}(x) x")]
                continue
            cases += [((name, why), defining(library, key, value), reason) for why, key, value, reason in (
                ("another value", "DEFINE", f"{name} 2", f"gives {name} the value `2`"),
                ("no value", "DEFINE", f"{name} ", f"gives {name} the value ``"),
                ("not defined", "UNDEFINE", name, f"does not define {name}"))]
        return cases

    @classmethod
    def cases_one(cls):
        cases = [("arguments", Ask(("--compiler=ccache no-such-compiler-of-cerastes", HOOK)),
                  "takes one program's name without arguments")]
        if "libc++" in cls.rows:
            cases.append(("libc++ twice", accept("wrong_libcxx_twice"), "defines _LIBCPP_VERSION twice"))
        if "libstdc++" in cls.rows:
            cases.append(("m32", accept("wrong_m32"), None))
            # in the current directory and not on PATH
            cases.append(("current directory", Ask(("--compiler=gxx_like", HOOK), cwd=str(FIXTURES)), "cannot be run"))
        return cases

    @classmethod
    def cases_wrong_run(cls):
        return [(name, accept(name, how="alone"), reason) for name, reason in WRONG_RUNS]

    @classmethod
    def cases_sleeps(cls):
        return [("sleeps", accept("wrong_sleeps", how="alone")),
                ("interrupt", accept("wrong_sleeps", how="alone", interrupt=True))]

    @classmethod
    def cases_cannot_run(cls):
        return [(why, Ask((f"--compiler={name}", HOOK))) for why, name in
                (("absent", str(FIXTURES / "absent")), ("not on PATH", "no-such-compiler-of-cerastes"),
                 ("not executable", str(cls.data)), ("a directory", str(FIXTURES)))]

    @classmethod
    def cases_library_named(cls):
        return [((name, options), options[0].partition("=")[2], accept(name, *options), reason) for name, options, reason in (
            ("gxx_like", ["--stdlib=libc++"], "when asked with -stdlib=libc++"),
            ("gxx_like", ["--stdlib=libstdc++"], "when asked with -stdlib=libstdc++"),
            ("clangxx_ignores_stdlib", ["--stdlib=libstdc++"], "and not the libstdc++ that --stdlib= names"))]

    @classmethod
    def cases_before_the_program(cls):
        program = f"--compiler={FIXTURES / 'wrong_sleeps'}"
        versioned = next((r for r in cls.rows if r.startswith("libstdc++-")), None)
        cases = [("twice", [program, program], "libstdc++", "--compiler= is given twice"),
                 ("empty", ["--compiler="], "libstdc++", "--compiler= names no program"),
                 ("a C program", [program], "c", "--compiler= is for C++ programs only"),
                 ("C by --std", [program, "--std=c23"], "libstdc++", "--compiler= is for C++ programs only")]
        if versioned is not None:
            cases.append(("a version", [program, f"--stdlib={versioned}"], "libstdc++", "names a version beside --compiler="))
        return [(why, Ask((*options, HOOK), program=source, how="alone"), reason) for why, options, source, reason in cases]

    def need_libstdcxx(self):
        if "libstdc++" not in self.rows:
            self.skipTest("no libstdc++ in the table")

    def one(self, label):
        return next((ask, reason) for why, ask, reason in self.cases_one() if why == label)

    def test_a_wrong_answer_is_refused(self):
        self.need_libstdcxx()
        for name, ask, reason in self.cases_wrong_answer():
            with self.subTest(name):
                run = self.got(ask)
                self.assert_refused(run, reason)
                self.assertIn(f"--compiler={FIXTURES / name} ", run.stderr)

    def test_every_switch_of_a_library_is_refused(self):
        for label, ask, reason in self.cases_switch():
            with self.subTest(label):
                self.assert_refused(self.got(ask), reason)

    def test_the_version_macro_of_libcxx_twice(self):
        if "libc++" not in self.rows:
            self.skipTest("no libc++ in the table")
        ask, reason = self.one("libc++ twice")
        self.assert_refused(self.got(ask), reason)

    def test_a_program_name_with_arguments(self):
        ask, reason = self.one("arguments")
        self.assert_refused(self.got(ask), reason)

    def test_the_directories_of_another_target_are_refused(self):
        self.need_libstdcxx()
        run = self.got(self.one("m32")[0])
        # where the 32-bit directory of the library is installed, the C directories are what differs
        self.assert_refused(run, "reads the C headers from" if "does not exist" not in run.stderr else "which does not exist")

    def test_a_program_that_answers_nothing_or_without_end(self):
        for name, ask, reason in self.cases_wrong_run():
            with self.subTest(name):
                run = self.got(ask)
                self.assert_refused(run, reason)
                # the limit on the output ends it, not the one on the time
                self.assertLess(run.taken, 3 * LIMIT_S)

    def test_a_program_that_sleeps_is_stopped_with_its_child(self):
        # anti-vacuity: the process list shows a `sleep` with its mark
        seen = self.mark(2)
        with subprocess.Popen(["sleep", seen]):
            self.assertEqual(self.sleepers(seen), 1)
        run = self.got(self.cases_sleeps()[0][1])
        self.assert_refused(run, "did not answer within 10 seconds")
        self.assertGreaterEqual(run.taken, LIMIT_S - 0.5)
        self.assertLess(run.taken, 4 * LIMIT_S)
        self.assertEqual(run.left, 0, "a process of the compiler is left")

    def test_an_interrupt_stops_the_program_too(self):
        run = self.got(self.cases_sleeps()[1][1])
        self.assertEqual(run.started, 2, "the program and its child did not start")
        self.assertIn("interrupted", run.stderr)
        self.assertEqual(run.left, 0, "a process of the compiler is left")

    def test_a_program_that_cannot_be_run(self):
        for why, ask in self.cases_cannot_run():
            with self.subTest(why):
                self.assert_refused(self.got(ask), "cannot be run")

    def test_a_name_without_a_slash_is_looked_for_on_path_alone(self):
        self.need_libstdcxx()
        ask, reason = self.one("current directory")
        self.assert_refused(self.got(ask), reason)

    def test_the_library_that_stdlib_names(self):
        for label, row, ask, reason in self.cases_library_named():
            with self.subTest(label):
                if row not in self.rows:
                    self.skipTest(f"no --stdlib={row} in the table")
                self.assert_refused(self.got(ask), reason)

    def test_what_is_refused_before_the_program_runs(self):
        for why, ask, reason in self.cases_before_the_program():
            with self.subTest(why):
                run = self.got(ask)
                self.assert_refused(run, reason)
                self.assertLess(run.taken, LIMIT_S - 1)
                self.assertEqual(run.left, 0)


class FixtureAcceptedTests(BuiltCerastes):

    @classmethod
    def cases_answer(cls):
        cases = [("gxx_like", [], "libstdc++"),
                 ("gxx_framework", [], "libstdc++"),
                 ("gxx_chatty", [], "libstdc++"),
                 ("gxx_unread", [], "libstdc++"),
                 ("clangxx_libcxx_like", [], "libc++"),
                 ("clangxx_libcxx_like", ["--stdlib=libc++"], "libc++"),
                 ("clangxx_libcxx_like", ["--stdlib=libstdc++"], "libstdc++")]
        # record 0083 item 3 (b): the framework directory of gxx_framework is left out on macOS alone
        return [((name, options), accept(name, *options)) for name, options, row in cases
                if row in cls.rows and (name != "gxx_framework" or sys.platform == "darwin")]

    @classmethod
    def cases_no_switch(cls):
        return [(define, accept(DEFINING[library], env=(("CERASTES_FIXTURE_DEFINE", define),))) for library, define in (
            ("libstdc++", "_GLIBCXX_DEBUG_BACKTRACE 1"), ("libstdc++", "_GLIBCXX_USE_CXX11_ABI 1"),
            ("libstdc++", "_GLIBCXX_ASSERTIONS 1"), ("libc++", "_LIBCPP_ABI_VERSION 1"),
            ("libc++", "_LIBCPP_ABI_NAMESPACE __1"), ("libc++", "_LIBCPP_HARDENING_MODE 4")) if library in cls.rows]

    @classmethod
    def cases_holder(cls):
        return [("holder", accept("gxx_holder", how="alone"))] if "libstdc++" in cls.rows else []

    @classmethod
    def cases_path(cls):
        if "libstdc++" not in cls.rows:
            return []
        path = (("PATH", f"{FIXTURES}{os.pathsep}{cls.env['PATH']}"),)
        return [("on PATH", Ask(("--compiler=gxx_like", HOOK), env=path)),
                ("relative", Ask((f"--compiler={FIXTURES.relative_to(rt.ROOT)}/gxx_like", HOOK)))]

    @classmethod
    def german(cls):
        return (("LC_ALL", "de_DE.UTF-8"), ("LANG", "de_DE.UTF-8"), ("LANGUAGE", "de"), ("LC_MESSAGES", "de_DE.UTF-8"))

    @classmethod
    def cases_translated(cls):
        return [("german", accept("gxx_like", env=cls.german()))] if "libstdc++" in cls.rows else []

    @classmethod
    def cases_read(cls):
        oldest = sorted((r for r in cls.rows if r.startswith("libstdc++-")),
                        key=lambda r: int(cls.env[rt.library_variable(r, "MAJOR")]))
        rows = (("gxx_oldest_like", oldest[0] if oldest else None, "libstdc++"),
                ("clangxx_libcxx_like", "libc++" if "libc++" in cls.rows else None, "libc++"))
        return [(name, row, Ask((f"--compiler={FIXTURES / name}",), program=wanted, how="prove"))
                for name, row, wanted in rows if row is not None]

    def need(self, *rows):
        for row in rows:
            if row not in self.rows:
                self.skipTest(f"no {row} in the table")

    def test_an_answer_that_is_accepted(self):
        for label, ask in self.cases_answer():
            with self.subTest(label):
                self.assert_accepted(self.got(ask))

    def test_a_macro_that_is_no_switch_is_accepted(self):
        for label, ask in self.cases_no_switch():
            with self.subTest(label):
                self.assert_accepted(self.got(ask))

    def test_a_process_that_the_program_leaves_behind_is_stopped(self):
        self.need("libstdc++")
        run = self.got(self.cases_holder()[0][1])
        self.assert_accepted(run)
        self.assertLess(run.taken, 4 * LIMIT_S)
        self.assertEqual(run.left, 0, "a process of the compiler is left")

    def test_a_name_on_path_and_a_relative_path(self):
        self.need("libstdc++")
        for _, ask in self.cases_path():
            self.assert_accepted(self.got(ask))

    def test_translated_messages(self):
        self.need("libstdc++")
        # anti-vacuity: in this environment the stand-in translates the lines of its list
        direct = subprocess.run([str(FIXTURES / "gxx_like"), "-x", "c++", "-std=c++20", "-E", "-dM", "-v", "-"],
                                input="#include <version>\n", capture_output=True, text=True, timeout=RUN_TIMEOUT_S,
                                env={**self.env, **dict(self.german())}, check=True)
        self.assertIn("Ende der Suchliste.", direct.stderr)
        self.assert_accepted(self.got(self.cases_translated()[0][1]))

    def test_the_library_that_is_read(self):
        """A whole verification: the success line names the row, and the number is that library's."""
        for name, row, ask in self.cases_read():
            with self.subTest(name):
                self.assert_built_with(self.got(ask), self.label(row))


class RealCompilerTests(BuiltCerastes):
    """The compilers of this machine: g++-<N> of each libstdc++ of the table, and clang++-<M> of its libc++."""

    @classmethod
    def found(cls, name):
        return shutil.which(name, path=cls.env.get("PATH")) is not None

    @classmethod
    def installations(cls):
        return [(r, cls.env[rt.library_variable(r, "MAJOR")]) for r in cls.rows if r.startswith("libstdc++-")]

    @classmethod
    def clangs(cls):
        """(a clang++, what it reads by itself): on Linux libstdc++, on macOS libc++."""
        by_itself = "libc++" if sys.platform == "darwin" else "libstdc++"
        names = [cls.env.get("CERASTES_CLANG_CXX", "")]
        if "libc++" in cls.rows and sys.platform != "darwin":
            names.append(f"clang++-{cls.env[rt.library_variable('libc++', 'MAJOR')]}")
        return [(n, by_itself) for n in names if n]

    # Each case: the label, the compiler, its Ask (None where the compiler is not there) and what is expected.
    @classmethod
    def cases_gxx(cls):
        return [(f"g++-{major}", f"g++-{major}",
                 Ask((f"--compiler=g++-{major}",), how="prove") if cls.found(f"g++-{major}") else None, row)
                for row, major in cls.installations()]

    @classmethod
    def cases_gxx_stdlib(cls):
        if "libc++" not in cls.rows:
            return []
        return [(f"g++-{major}", f"g++-{major}",
                 Ask((f"--compiler=g++-{major}", "--stdlib=libc++", HOOK)) if cls.found(f"g++-{major}") else None, row)
                for row, major in cls.installations()]

    @classmethod
    def cases_clang(cls):
        return [(name, name, Ask((f"--compiler={name}",), program=by_itself, how="prove") if cls.found(name) else None,
                 by_itself) for name, by_itself in cls.clangs()]

    @classmethod
    def cases_clang_libcxx(cls):
        if "libc++" not in cls.rows:
            return []
        return [(name, name, Ask((f"--compiler={name}", "--stdlib=libc++"), program="libc++", how="prove")
                 if cls.found(name) else None, "libc++") for name, _ in cls.clangs()]

    def asked_of(self, compiler, ask):
        if ask is None:
            self.skipTest(f"no {compiler} on this machine")
        return self.got(ask)

    def test_gxx_chooses_its_own_libstdcxx(self):
        if not self.installations():
            self.skipTest("no libstdc++ in the table")
        for name, compiler, ask, row in self.cases_gxx():
            with self.subTest(name):
                self.assert_built_with(self.asked_of(compiler, ask), self.label(row))

    def test_gxx_takes_no_stdlib(self):
        if not self.installations() or "libc++" not in self.rows:
            self.skipTest("this needs a libstdc++ and a libc++ in the table")
        for name, compiler, ask, _ in self.cases_gxx_stdlib():
            with self.subTest(name):
                self.assert_refused(self.asked_of(compiler, ask), "when asked with -stdlib=libc++")

    def test_clang_chooses_what_it_reads(self):
        for name, compiler, ask, row in self.cases_clang():
            with self.subTest(name):
                self.assert_built_with(self.asked_of(compiler, ask), self.label(row))

    def test_clang_with_stdlib_libcxx(self):
        if "libc++" not in self.rows:
            self.skipTest("no libc++ in the table")
        for name, compiler, ask, row in self.cases_clang_libcxx():
            with self.subTest(name):
                self.assert_built_with(self.asked_of(compiler, ask), self.label(row))


if __name__ == "__main__":
    unittest.main()
