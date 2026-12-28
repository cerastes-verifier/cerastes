#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Contracts that also run (decision 0008, "Amended by S17"): build annotated programs with
-DCERASTES_RUN_CONTRACTS=1 and =2 by an ordinary C++26 compiler and run them.

    run_contracts.py [--cxx CXX] [-j N] [-v] [file|dir ...]
    run_contracts.py --sweep [dir ...] --level 1|2 [--cxx CXX] [-j N] [--opt O0 ...] [--flags=...] [--report FILE]

The tests carry, in the leading comment block, beside the `// expect:` lines that run_tests.py reads:

    // run-contracts: ok                        both levels build and run silently with exit status 0
    // run-contracts: 1 ok                      (one level; levels 1 and 2 are each named exactly once)
    // run-contracts: 2 stops post @ L14        a violation of this kind (pre, post, assert) at this line, SIGABRT
    // run-contracts: 2 refused must be const @ L9
                                                does not compile; the FIRST error line holds this text and is at this line
                                                of the test (`@ none`: not in the test, as an `#error` of the header)
    // run-contracts-flags: -std=c++20          instead of `-std=c++26 -fcontracts` (refused verdicts only)

Each verdict is checked at -O0 and at -O2.  A `.c` file is compiled as C23 (where the opt-in does nothing).  With no
path the run is tests/run_contracts (every test there needs the lines) and the run_contracts* examples of the page
"ordinary-compilers".  A canary goes first: one program that must stop and one that must not; if either is wrong,
every result fails.  tests/README.md, "Tests that run", is the description.

The compiler is --cxx, else the GCC that build/env.sh names, else the highest g++-N on PATH.  On Linux with GCC 16
or later the canary must behave (red otherwise, never a skip); without such a GCC the run prints a note and succeeds;
on macOS the canary decides.  An explicit --cxx is never skipped.

A test tied to a C++ library (`// verify-options: --stdlib=...`, record 0083 item 9) whose library this compiler does not
read is left out: every test tied to libc++, and one tied to `libstdc++-<N>` unless the compiler is GCC <N>.  A lane test
left out is named on a SKIP line.

--sweep builds every `verified` test with a `main` in C++20 mode with and without the opt-in by the same command
otherwise, runs both and requires the same exit status and output.  Programs run with an empty standard input and a
time limit; a program that both builds do not finish in time is reported as `timeout`, never as `same`.

Exit status: 0 everything passed (or the lane is not available), 1 a failure, 2 a usage or environment error.
"""

from __future__ import annotations

import argparse
import collections
import concurrent.futures
import dataclasses
import functools
import os
import re
import resource
import shlex
import shutil
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import run_tests as rt  # noqa: E402  (the header parser, the job count, the process handling: the harness's own)

ROOT = rt.ROOT
# every test of this directory needs the lines; of the examples, every file whose name starts with EXAMPLE_PREFIX
TEST_DIR = Path("tests/run_contracts")
EXAMPLE_DIR = rt.DOC_EXAMPLES / "ordinary-compilers"
EXAMPLE_PREFIX = "run_contracts"
SUFFIXES = (".c", ".cpp")
STANDARD_FLAGS = ("-std=c++26", "-fcontracts")
C_FLAGS = ("-x", "c", "-std=c23")
WARNINGS = ("-Wall", "-Wextra", "-Werror")
OPTS = ("-O0", "-O2")
REQUIRED_LEVELS = (1, 2)
MIN_GCC = 16
COMPILE_TIMEOUT_S = 600
RUN_TIMEOUT_S = 20
SWEEP_RUN_TIMEOUT_S = 10
MACRO = "CERASTES_RUN_CONTRACTS"
KINDS = ("pre", "post", "assert")

_LINE_RE = re.compile(r"^//\s*run-contracts:\s*(.*?)\s*$")
_FLAGS_RE = re.compile(r"^//\s*run-contracts-flags:\s*(.*?)\s*$")
# a comment that nearly spells a directive would otherwise be a comment, and the test would run without it
_NEAR_RE = re.compile(r"^//\s*run[-_ ]?contracts?\b", re.IGNORECASE)
_VERDICT_RE = re.compile(r"^(?:(?P<level>[1-9]) )?(?P<verdict>ok|stops|refused)(?: (?P<rest>.*\S))?$")
_STOPS_RE = re.compile(r"^(?P<kind>pre|post|assert) @ L(?P<line>[1-9][0-9]*)$")
_REFUSED_RE = re.compile(r"^(?P<text>.*\S) @ (?:L(?P<line>[1-9][0-9]*)|none)$")
_VIOLATION_RE = re.compile(
    r"\Acontract violation in function (?P<function>[^\n]*?) at (?P<file>[^\n]+?):(?P<line>[0-9]+): (?P<text>[^\n]*)\n"
    r"\[assertion_kind: (?P<kind>[a-z]+), semantic: enforce, mode: predicate_false, terminating: yes\]\n"
    r"terminate called without an active exception\n\Z")
_ERROR_LINE_RE = re.compile(r"(?:^|: )(?:fatal )?error: |internal compiler error|sorry, unimplemented")


class HeaderError(Exception):
    """A test's `run-contracts` lines are wrong or missing."""


class UsageError(Exception):
    pass


@dataclasses.dataclass(frozen=True)
class Verdict:
    kind: str  # "ok", "stops" or "refused"
    contract: str = ""  # stops: pre, post or assert
    line: int = 0  # stops; refused: the line of the first error in the test, 0 for `@ none`
    text: str = ""  # refused

    def __str__(self) -> str:
        if self.kind == "stops":
            return f"stops {self.contract} @ L{self.line}"
        if self.kind == "refused":
            return f"refused {self.text} @ " + (f"L{self.line}" if self.line else "none")
        return "ok"


@dataclasses.dataclass(frozen=True)
class TestPlan:
    verdicts: dict  # {level: Verdict}
    flags: "tuple[str, ...] | None" = None


def parse_plan(text: str) -> TestPlan:
    """The `run-contracts` lines of a test, or HeaderError (a test that says nothing about a level is one)."""
    verdicts: dict[int, Verdict] = {}
    flags: "tuple[str, ...] | None" = None
    in_header = True
    for lineno, raw in enumerate(text.splitlines(), start=1):
        line = raw.strip()
        if in_header and line and not line.startswith("//"):
            in_header = False
        match = _LINE_RE.match(line)
        flags_match = _FLAGS_RE.match(line)
        if not in_header:
            if match or flags_match:
                raise HeaderError(f"L{lineno}: `run-contracts` lines must be in the leading comment block")
            continue
        if flags_match:
            if flags is not None:
                raise HeaderError(f"L{lineno}: more than one `run-contracts-flags:` line")
            flags = tuple(shlex.split(flags_match.group(1)))
            if not flags:
                raise HeaderError(f"L{lineno}: `run-contracts-flags:` names no flag")
            continue
        if not match:
            if _NEAR_RE.match(line):
                raise HeaderError(f"L{lineno}: `{line}` looks like a `run-contracts` line but is not one")
            continue
        parsed = _VERDICT_RE.match(match.group(1))
        if parsed is None:
            raise HeaderError(f"L{lineno}: cannot parse `run-contracts: {match.group(1)}`")
        level, verdict, rest = parsed.group("level"), parsed.group("verdict"), parsed.group("rest")
        if verdict == "ok":
            if rest is not None:
                raise HeaderError(f"L{lineno}: `ok` takes nothing after it")
            entry = Verdict("ok")
        elif verdict == "stops":
            stops = _STOPS_RE.match(rest or "")
            if stops is None:
                raise HeaderError(f"L{lineno}: `stops` is `stops <{'|'.join(KINDS)}> @ L<line>`")
            entry = Verdict("stops", contract=stops.group("kind"), line=int(stops.group("line")))
        else:
            refused = _REFUSED_RE.match(rest or "")
            if refused is None:
                raise HeaderError(f"L{lineno}: `refused` is `refused <text of the error> @ L<line>` or `... @ none`")
            entry = Verdict("refused", text=refused.group("text"), line=int(refused.group("line") or 0))
        if level is None:
            if entry.kind != "ok":
                raise HeaderError(f"L{lineno}: only `ok` may stand without a level")
            if any(n in verdicts for n in REQUIRED_LEVELS):
                raise HeaderError(f"L{lineno}: `ok` without a level covers both levels: no other line for them")
            verdicts.update({n: entry for n in REQUIRED_LEVELS})
            continue
        if int(level) in verdicts:
            raise HeaderError(f"L{lineno}: level {level} is named twice")
        verdicts[int(level)] = entry
    if not verdicts:
        raise HeaderError("no `// run-contracts:` line in the leading comment block")
    missing = [n for n in REQUIRED_LEVELS if n not in verdicts]
    if missing:
        raise HeaderError(f"no `run-contracts:` line for level {', '.join(map(str, missing))} (name both levels)")
    if flags is not None and any(v.kind != "refused" for v in verdicts.values()):
        raise HeaderError("`run-contracts-flags:` replaces the flags that turn contracts on: it goes with `refused` only")
    return TestPlan(verdicts, flags)


# ---------------------------------------------------------------------------
# The compiler
# ---------------------------------------------------------------------------

def run(cmd: list, timeout: int, cwd: "Path | None" = None) -> "subprocess.CompletedProcess | None":
    """The command in a session of its own, everything it leaves killed (run_tests.run_in_group); None on a timeout.
    Standard input is empty."""
    try:
        return rt.run_in_group([str(c) for c in cmd], dict(os.environ, LC_ALL="C"), timeout, cwd=cwd, text=True)
    except subprocess.TimeoutExpired:
        return None


def compiler_identity(cxx: str, tmp: Path) -> "tuple[str, int]":
    """("gcc"|"clang"|"other", major version), by the predefined macros; ("none", 0) when it cannot be run."""
    try:
        done = run([cxx, "-dM", "-E", "-x", "c++", os.devnull], 60, cwd=tmp)
    except OSError:
        return ("none", 0)
    if done is None or done.returncode != 0:
        return ("other", 0)
    macros = dict(re.findall(r"^#define (__clang__|__GNUC__) (\S+)", done.stdout, re.M))
    if "__clang__" in macros:
        return ("clang", 0)
    if "__GNUC__" in macros and macros["__GNUC__"].isdigit():
        return ("gcc", int(macros["__GNUC__"]))
    return ("other", 0)


def path_gcc(path: "str | None" = None) -> "str | None":
    """The highest-numbered g++-N on PATH."""
    best: "tuple[int, str] | None" = None
    for directory in (path if path is not None else os.environ.get("PATH", "")).split(os.pathsep):
        try:
            names = os.listdir(directory or ".")
        except OSError:
            continue
        for name in names:
            m = re.fullmatch(r"g\+\+-([0-9]+)", name)
            candidate = os.path.join(directory, name)
            if m and os.access(candidate, os.X_OK) and (best is None or int(m.group(1)) > best[0]):
                best = (int(m.group(1)), candidate)
    return best[1] if best else None


def find_compiler(explicit: "str | None", env: dict) -> "str | None":
    """--cxx, else build/env.sh's GCC, else the highest g++-N on PATH."""
    if explicit:
        return str(Path(explicit).resolve()) if os.sep in explicit else (shutil.which(explicit) or explicit)
    return env.get("CERASTES_GCC_CXX") or path_gcc(env.get("PATH"))


def include_flags(env: dict) -> list:
    include = env.get("CERASTES_INCLUDE_DIR") or str(ROOT / "include")
    return ["-I", include, "-I", rt.vlibc_include_dir(env)]


def compile_command(cxx: str, source: Path, out: Path, level: "int | None", opt: str, flags: "tuple | None",
                    includes: list, extra: "list | None" = None) -> list:
    """The command of one build.  `level` None: without the opt-in."""
    if flags is None:
        flags = C_FLAGS if source.suffix == ".c" else STANDARD_FLAGS
    define = [] if level is None else [f"-D{MACRO}={level}"]
    return [cxx, *flags, *WARNINGS, opt, *define, *includes, *(extra or []), str(source), "-o", str(out)]


def first_error(output: str) -> str:
    return next((line for line in output.splitlines() if _ERROR_LINE_RE.search(line)), "")


def judge(verdict: Verdict, build: "subprocess.CompletedProcess | None",
          ran: "subprocess.CompletedProcess | None", source: str) -> list:
    """What is wrong with one build and run against its verdict; [] is the only pass.  `ran` is None when the program
    did not finish in time (only looked at when the build succeeded)."""
    if build is None:
        return ["the compiler did not finish in time"]
    if verdict.kind == "refused":
        if build.returncode == 0:
            return ["compiled; expected a refusal"]
        if build.returncode < 0:
            return [f"the compiler was killed by signal {-build.returncode}"]
        line = first_error(build.stderr)
        if verdict.text not in line:
            return [f"the first error is not `{verdict.text}`: {line or _tail(build.stderr)}"]
        at = re.match(re.escape(source) + r":([0-9]+):", line)
        if (int(at.group(1)) if at else 0) != verdict.line:
            expected = f"at L{verdict.line} of the test" if verdict.line else "outside the test (`@ none`)"
            return [f"the first error is not {expected}: {line}"]
        return []
    if build.returncode != 0:
        return [f"did not compile: {first_error(build.stderr) or _tail(build.stderr)}"]
    if ran is None:
        return ["the program did not finish in time"]
    if verdict.kind == "ok":
        problems = []
        if ran.returncode != 0:
            problems.append(f"exit status {ran.returncode}, expected 0")
        if ran.stdout or ran.stderr:
            problems.append(f"output where none is expected: {_tail(ran.stdout + ran.stderr)}")
        return problems
    found = _VIOLATION_RE.match(ran.stderr)
    if ran.returncode != -signal.SIGABRT:
        return [f"exit status {ran.returncode}, expected a violation (SIGABRT): {_tail(ran.stdout + ran.stderr)}"]
    if found is None:
        return [f"aborted without exactly the violation text: {_tail(ran.stderr)}"]
    problems = []
    if found.group("file") != source:
        problems.append(f"the violation is in {found.group('file')}, not in {source}")
    if found.group("kind") != verdict.contract:
        problems.append(f"a {found.group('kind')} violation, expected {verdict.contract}")
    if int(found.group("line")) != verdict.line:
        problems.append(f"at line {found.group('line')}, expected L{verdict.line}")
    if ran.stdout:
        problems.append(f"output beside the violation: {_tail(ran.stdout)}")
    return problems


def _tail(text: str, limit: int = 4) -> str:
    lines = text.strip().splitlines()
    return " / ".join(lines[:limit]) if lines else "(nothing)"


class Lane:
    """One compiler and one temporary directory."""

    def __init__(self, cxx: str, env: dict, tmp: Path):
        self.cxx = cxx
        self.includes = include_flags(env)
        self.tmp = tmp
        self.counter = 0

    def fresh(self) -> Path:
        directory = Path(tempfile.mkdtemp(dir=self.tmp))
        return directory

    def build(self, source: Path, level, opt: str, flags=None, extra=None):
        directory = self.fresh()
        binary = directory / "program"
        done = run(compile_command(self.cxx, source, binary, level, opt, flags, self.includes, extra),
                   COMPILE_TIMEOUT_S, cwd=directory)
        return done, binary

    def check(self, source: Path, verdict: Verdict, level: int, opt: str, flags=None) -> list:
        build, binary = self.build(source, level, opt, flags)
        ran = None
        if verdict.kind != "refused" and build is not None and build.returncode == 0:
            try:
                ran = run([binary], RUN_TIMEOUT_S, cwd=binary.parent)
            except OSError as error:
                return [f"the program could not be run: {error}"]
        return judge(verdict, build, ran, str(source))


# ---------------------------------------------------------------------------
# The canary
# ---------------------------------------------------------------------------

CANARY_STOP = """#include <cerastes.h>
static int f(const int n)
    CERASTES_REQUIRES(n > 0)
{
    return n;
}
int main() { return f(0); }
"""
CANARY_STOP_LINE = 3
CANARY_QUIET = """#include <cerastes.h>
static int f(const int n)
    CERASTES_REQUIRES(n > 0)
    CERASTES_ENSURES(r, r == n)
{
    CERASTES_CHECK(n > 0);
    return n;
}
int main() { return f(1) == 1 ? 0 : 1; }
"""


def canary(lane: Lane) -> list:
    """What is wrong with the lane itself; [] means its results can be believed."""
    problems = []
    for name, text, level, verdict in (
            ("canary_stop.cpp", CANARY_STOP, 1, Verdict("stops", contract="pre", line=CANARY_STOP_LINE)),
            ("canary_quiet.cpp", CANARY_QUIET, 2, Verdict("ok"))):
        source = lane.tmp / name
        source.write_text(text, encoding="utf-8")
        for opt in OPTS:
            problems += [f"canary {name} {opt}: {p}" for p in lane.check(source, verdict, level, opt)]
    return problems


# ---------------------------------------------------------------------------
# The test run
# ---------------------------------------------------------------------------

def relative(path: Path) -> str:
    try:
        return path.resolve().relative_to(ROOT.resolve()).as_posix()
    except ValueError:
        return str(path)


def sources_under(directory: Path) -> list:
    return sorted(p for p in directory.rglob("*") if p.is_file() and p.suffix in SUFFIXES)


def default_tests(root: Path = ROOT) -> list:
    """Every test of tests/run_contracts and the run_contracts* examples.  A missing test directory, or an empty one,
    is an error: nothing run must not pass."""
    directory = root / TEST_DIR
    tests = sources_under(directory) if directory.is_dir() else []
    if not tests:
        raise UsageError(f"no test under {TEST_DIR}")
    examples = root / EXAMPLE_DIR
    if examples.is_dir():
        tests += [p for p in sources_under(examples) if p.name.startswith(EXAMPLE_PREFIX)]
    return tests


def selected_tests(paths: list) -> list:
    if not paths:
        return default_tests()
    tests = []
    for name in paths:
        path = Path(name).resolve()
        if path.is_dir():
            found = sources_under(path)
            if not found:
                raise UsageError(f"no test under {name}")
            tests += found
        elif path.is_file():
            tests.append(path)
        else:
            raise UsageError(f"no such file or directory: {name}")
    return tests


def test_problems(lane: Lane, path: Path) -> list:
    try:
        plan = parse_plan(path.read_text(encoding="utf-8"))
    except (HeaderError, OSError, UnicodeDecodeError) as error:
        return [str(error)]
    problems = []
    for level, verdict in sorted(plan.verdicts.items()):
        for opt in OPTS:
            problems += [f"level {level} {opt}: {p}" for p in lane.check(path.resolve(), verdict, level, opt, plan.flags)]
    return problems


def run_lane(lane: Lane, tests: list, jobs: int, verbose: bool = False, out=None) -> int:
    out = sys.stdout if out is None else out
    wrong = canary(lane)
    if wrong:
        for problem in wrong:
            print(problem, file=out)
        for path in tests:
            print(f"FAIL  {relative(path)}: the canary failed, no result of this compiler can be believed", file=out)
        print(f"run_contracts: the canary failed\n0 passed, {len(tests)} failed", file=out, flush=True)
        return 1
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        for path, problems in zip(tests, pool.map(lambda p: test_problems(lane, p), tests)):
            if problems:
                failed += 1
                print(f"FAIL  {relative(path)}", file=out)
                for problem in problems[:None if verbose else 8]:
                    print(f"      {problem}", file=out)
            else:
                print(f"PASS  {relative(path)}", file=out)
            out.flush()
    print(f"run_contracts: compiler {lane.cxx}\n{len(tests) - failed} passed, {failed} failed", file=out, flush=True)
    return 1 if failed else 0


# ---------------------------------------------------------------------------
# The sweep
# ---------------------------------------------------------------------------

_COMMENT_RE = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
_MAIN_RE = re.compile(r"\bmain\s*\(")


def has_main(text: str) -> bool:
    return _MAIN_RE.search(_COMMENT_RE.sub(" ", text)) is not None


def reads_another_library(header: "rt.Expectation", gcc_major) -> bool:
    """Whether the test is tied to a C++ library that the compiler here does not read (record 0083 item 9): libc++, or a
    version of libstdc++ that is not the compiler's own.  `gcc_major` is a function: GCC's major version, or None for another
    compiler; it is asked only where a tie names a version."""
    library = rt.tied_library(header)
    if library is None or library == "libstdc++":
        return False
    if library == "libc++":
        return True
    major = gcc_major()
    return major is None or library != f"libstdc++-{major}"


def left_out(path: Path, gcc_major) -> bool:
    """reads_another_library of a lane test; a file without a harness header is tied to nothing."""
    try:
        header = rt.parse_header(path.read_text(encoding="utf-8"), path.suffix)
    except (OSError, UnicodeDecodeError, rt.HeaderError):
        return False
    return reads_another_library(header, gcc_major)


def sweep_extra(path: Path, gcc_major=lambda: None) -> "list | None":
    """The extra compiler arguments of a test the sweep takes, or None when it does not take it: a `verified` test with
    a `main` that runs in C++20 mode on this platform."""
    try:
        text = path.read_text(encoding="utf-8")
        header = rt.parse_header(text, path.suffix)
    except (OSError, UnicodeDecodeError, rt.HeaderError):
        return None
    modes = header.modes or rt.DEFAULT_MODES[path.suffix]
    if header.kind != "verified" or "c++20" not in modes or header.platform not in (None, rt.HOST_PLATFORM):
        return None
    if not has_main(text) or reads_another_library(header, gcc_major):
        return None
    if rt.SYSTEM_FIXTURE_OPTION in header.verify_options:
        return ["-isystem", str(rt.SYSTEM_FIXTURE_DIR)]
    return []


def sweep_programs(paths: list, gcc_major=lambda: None) -> list:
    """[(path, extra arguments)] of every program under the given directories (default: tests and the doc examples)."""
    directories = [Path(p).resolve() for p in paths] if paths else [ROOT / d for d in rt.DEFAULT_PATHS]
    programs = []
    for directory in directories:
        if directory.is_file():
            candidates = [directory]
        elif directory.is_dir():
            candidates = sources_under(directory)
        else:
            raise UsageError(f"no such file or directory: {directory}")
        for path in candidates:
            extra = sweep_extra(path, gcc_major)
            if extra is not None:
                programs.append((path, extra))
    if not programs:
        raise UsageError("no `verified` program with a `main` in C++20 mode")
    return programs


def normalized_error(output: str) -> str:
    """The first error of a build without the places and names in it, for counting causes."""
    line = first_error(output) or next((l for l in output.splitlines() if "undefined reference" in l), "") or _tail(output, 1)
    line = re.sub(r"^.*?(?:fatal )?error: ", "", line)
    line = re.sub(r"^.*?(undefined reference to )", r"\1", line)
    line = re.sub(r"‘[^’]*’|'[^']*'|`[^']*'", "'X'", line)
    line = re.sub(r"(?<![A-Za-z_])[0-9]+", "N", line)
    return line.strip()


def _comparable(done: "subprocess.CompletedProcess") -> tuple:
    # addresses and process ids differ between two runs of one program (a sanitizer's reports print them)
    def clean(text: str) -> str:
        return re.sub(r"0x[0-9a-fA-F]+|==[0-9]+==", "#", text)
    return (done.returncode, clean(done.stdout), clean(done.stderr))


def compare_runs(plain: "subprocess.CompletedProcess | None",
                 opted: "subprocess.CompletedProcess | None") -> "tuple[str, str]":
    """(status, detail) of the two runs of one program."""
    if opted is not None and "contract violation in function" in opted.stderr:
        m = re.search(r" at ([^\n]+?:[0-9]+): [^\n]*\n\[assertion_kind: ([a-z]+)", opted.stderr)
        return ("STOPPED", f"{m.group(2)} at {m.group(1)}" if m else _tail(opted.stderr))
    if plain is None and opted is None:
        return ("timeout", "neither build finishes in time: not compared")
    if plain is None or opted is None:
        return ("DIFFERENT", f"only the program {'without' if plain is None else 'with'} the opt-in did not finish in time")
    if _comparable(plain) != _comparable(opted):
        return ("DIFFERENT", f"exit status {plain.returncode} without, {opted.returncode} with; "
                             f"{_tail(opted.stderr or opted.stdout)}")
    return ("same", "" if plain.returncode == 0 else f"exit status {plain.returncode}")


def sweep_one(lane: Lane, path: Path, extra: list, level: int, opt: str) -> "tuple[str, str]":
    """(status, detail): `same`, `no-base` (does not build without the opt-in), `refused` (builds only without it),
    `STOPPED`, `DIFFERENT` or `timeout`."""
    flags = ("-x", "c++", *STANDARD_FLAGS, "-U__CERASTES__")
    source = path.resolve()
    plain, plain_binary = lane.build(source, None, opt, flags, extra)
    if plain is None or plain.returncode != 0:
        return ("no-base", "the compiler did not finish in time" if plain is None else normalized_error(plain.stderr))
    opted, opted_binary = lane.build(source, level, opt, flags, extra)
    if opted is None or opted.returncode != 0:
        return ("refused", "the compiler did not finish in time" if opted is None else normalized_error(opted.stderr))
    runs = []
    for binary in (plain_binary, opted_binary):
        runs.append(run([binary], SWEEP_RUN_TIMEOUT_S, cwd=binary.parent))
    return compare_runs(*runs)


def run_sweep(lane: Lane, programs: list, level: int, opts: list, jobs: int, extra_flags: list,
              report: "Path | None", out=None) -> int:
    out = sys.stdout if out is None else out
    wrong = canary(lane)
    if wrong:
        for problem in wrong:
            print(problem, file=out)
        print("run_contracts: the canary failed; no sweep", file=out, flush=True)
        return 1
    work = [(path, extra + extra_flags, opt) for path, extra in programs for opt in opts]
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        results = list(pool.map(lambda w: sweep_one(lane, w[0], w[1], level, w[2]), work))
    rows = [(status, relative(path), opt, detail) for (path, _extra, opt), (status, detail) in zip(work, results)]
    lines = [f"# sweep at level {level}, compiler {lane.cxx}, {' '.join(extra_flags) or 'no extra flags'}"]
    lines += [f"{status}\t{name}\t{opt}\t{detail}" for status, name, opt, detail in rows]
    summary = [f"sweep: {len(programs)} programs at level {level}, {' and '.join(opts)}"]
    for opt in opts:
        counts = collections.Counter(status for status, _n, o, _d in rows if o == opt)
        summary.append(f"  {opt}: " + ", ".join(f"{counts[s]} {s}" for s in
                       ("same", "refused", "no-base", "timeout", "DIFFERENT", "STOPPED") if counts[s]))
    for status, title in (("refused", "does not build with the opt-in"), ("no-base", "does not build without the opt-in")):
        causes = collections.Counter(d for s, _n, o, d in rows if s == status and o == opts[0])
        if causes:
            summary.append(f"{title} ({opts[0]}), by first error:")
            summary += [f"  {count:4d}  {cause}" for cause, count in causes.most_common()]
    bad = [r for r in rows if r[0] in ("STOPPED", "DIFFERENT")]
    for status, name, opt, detail in bad:
        summary.append(f"{status}  {name} {opt}: {detail}")
    if report is not None:
        report.write_text("\n".join(lines + [""] + summary) + "\n", encoding="utf-8")
    print("\n".join(summary), file=out)
    print(f"run_contracts: {len(bad)} stopped or different", file=out, flush=True)
    return 1 if bad else 0


# ---------------------------------------------------------------------------
# The command line
# ---------------------------------------------------------------------------

def limit_core_dumps() -> None:
    """A soft core limit of 1 byte, inherited by every program run here: a stop is an abort, and a machine whose
    core_pattern is a pipe takes a core of it even at limit 0."""
    soft, hard = resource.getrlimit(resource.RLIMIT_CORE)
    if hard == resource.RLIM_INFINITY or hard >= 1:
        resource.setrlimit(resource.RLIMIT_CORE, (1, hard))


def availability(explicit: bool, cxx: "str | None", tmp: Path, platform: str = sys.platform) -> "str | None":
    """Why the lane does not run here, or None when it must."""
    if cxx is None:
        return "no g++ found"
    if explicit:
        return None
    family, major = compiler_identity(cxx, tmp)
    if family != "gcc" or major < MIN_GCC:
        what = {"gcc": f"GCC {major}", "none": "a compiler that cannot be run", "clang": "clang", "other": "no GCC"}[family]
        return f"{cxx} is {what}, not GCC {MIN_GCC} or later"
    return None


def parse_args(argv: list) -> argparse.Namespace:
    parser = argparse.ArgumentParser(prog="run_contracts.py", description="contracts that also run (decision 0008)")
    parser.add_argument("paths", nargs="*")
    parser.add_argument("--cxx")
    parser.add_argument("-j", "--jobs", type=int)
    parser.add_argument("-v", "--verbose", action="store_true")
    parser.add_argument("--sweep", action="store_true")
    parser.add_argument("--level", type=int, choices=REQUIRED_LEVELS)
    parser.add_argument("--opt", action="append", choices=("O0", "O2"))
    parser.add_argument("--flags", default="", help="sweep: extra compiler flags of both builds")
    parser.add_argument("--report", type=Path)
    args = parser.parse_args(argv)
    if args.jobs is not None and args.jobs < 1:
        parser.error("-j needs a positive number")
    if args.sweep and args.level is None:
        parser.error("--sweep needs --level 1 or --level 2")
    if not args.sweep and (args.level or args.opt or args.flags or args.report):
        parser.error("--level, --opt, --flags and --report belong to --sweep")
    return args


def main(argv: list) -> int:
    args = parse_args(argv)
    try:
        jobs = args.jobs if args.jobs is not None else rt.default_jobs()
        env = rt.load_env()
        limit_core_dumps()
        with tempfile.TemporaryDirectory(prefix="cerastes-run-contracts-") as name:
            tmp = Path(name).resolve()
            cxx = find_compiler(args.cxx, env)
            reason = availability(args.cxx is not None, cxx, tmp)
            if reason is None and sys.platform == "darwin" and args.cxx is None and canary(Lane(cxx, env, tmp)):
                reason = f"the canary does not behave with {cxx}"
            if reason is not None:
                print(f"run_contracts: not run: {reason} (contracts that run need GCC {MIN_GCC} or later)")
                return 0
            lane = Lane(cxx, env, tmp)

            @functools.lru_cache(maxsize=1)
            def gcc_major():
                family, major = compiler_identity(cxx, tmp)
                return major if family == "gcc" else None
            if args.sweep:
                programs = sweep_programs(args.paths, gcc_major)
                return run_sweep(lane, programs, args.level, [f"-{o}" for o in (args.opt or ["O0", "O2"])], jobs,
                                 shlex.split(args.flags), args.report)
            tests = selected_tests(args.paths)
            skipped = [t for t in tests if left_out(t, gcc_major)]
            for t in skipped:
                print(f"SKIP  {relative(t)}: tied to a C++ library that {cxx} does not read (record 0083 item 9)")
            if tests and len(skipped) == len(tests):
                raise UsageError("every selected test is tied to a library that the compiler does not read: nothing to run")
            return run_lane(lane, [t for t in tests if t not in skipped], jobs, args.verbose)
    except (UsageError, rt.UsageError) as error:
        print(f"run_contracts: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    rt.install_stop_handlers()
    sys.exit(main(sys.argv[1:]))
