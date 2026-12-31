#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""cerastes test harness.

Every test file starts with a header of `//` comment lines carrying its
expectations (grammar in tests/README.md):

    // expect: verified
    // expect: error <category> @ L<line>                (one line per error; .vpr: <category>[:<reason>];
                                                         C and C++: function-type:<row category> only)
    // expect: rejected <diag> @ L<line>                 (one line per diagnostic; C and C++ only;
    //                                                    frontend-warning lines may list its warnings)
    // expect: frontend-ok
    // expect: frontend-error <diag> @ L<line>           (one line per diagnostic)
    // expect: frontend-warning <diag> @ L<line>        (also lists the warnings of a verified or
    //                                                    error test)
    // expect: frontend-refused <substring>              (needs cerastes-fe-options)
    // expect: driver-refused <substring>                (needs verify-options; `cerastes verify` refuses)
    // cerastes-fe-options: <options>                    (only with frontend-refused)
    // verify-options: <options>                         (only with verified, error or rejected;
    //                                                    today --strict-init, --strict-owner, -D<name>[=<value>]
    //                                                    --stdlib=<library> and --compiler=<fixture>, which tie
    //                                                    a C++ test)
    // timeout: <seconds>                                (301 to 3600; only with verified or error, and
    //                                                    required exactly under tests/long/: record 0057)
    // expect: golden
    // expect: native-ok                                 (accompanies an outcome)
    // mode: c++20 | c23                                 (C and C++ only)
    // twin: <repo-relative test path>                   (tests/annotations/negative/)

`.vpr` files run directly through Silicon.  `.c`/`.cpp` files with
`frontend-ok` run through the stock EDG front end (scripts/cpfe.sh).
`.c`/`.cpp` files with `golden` run through the cerastes front end with its IL
walker (scripts/cerastes-fe.sh <mode option> --cerastes_walk <file>, from the
repository root), and its output must equal the golden file byte for byte:
stdout, then, if stderr is not empty, a line `--- stderr ---` and stderr.
The golden file is `<test>.golden` for a test with one mode and
`<test>.<mode>.golden` for each mode of a test with several.
`verified`, `error` and `rejected` tests (C and C++) run `cerastes verify`
(decision 0011) once per mode, from the repository root:

    build/cerastes verify <file> --std=<c++20|c23> --keep-vpr=build/vpr/<file>.<mode>.vpr

Exit status 0 means verified (a `<file>: verified (...)` line), 1 means
verification errors (`<file>:<line>: error: <category>: <message>` lines, each
possibly followed by `note:` lines), 2 means the program was not accepted (EDG
format diagnostics on stderr), 3 or anything else a tool failure, which fails
whatever the test expects (so does a timeout or a crash).  The expectation must
match exactly, as for `.vpr` tests and for `frontend-error` tests; the
categories are DRIVER_CATEGORIES.  Each run must leave the `--keep-vpr` file and
its `.map`; the harness writes `build/vpr/MANIFEST` for scripts/lint_viper.py.

`frontend-error`/`frontend-warning` tests run the cerastes front end with
`--brief_diagnostics --display_error_number --no_colors` and compare the
multisets of (EDG diagnostic tag, line) it prints; the tag table is the
generated err_data.h/err_codes.h of the active EDG build ($CERASTES_EDG_GEN).
`frontend-refused` tests run the cerastes front end with the options of
`// cerastes-fe-options:` instead of a mode option and require that the driver
refuses them: see tests/README.md.
`driver-refused` tests run `cerastes verify` as a `verified` test does and require that the driver refuses the command
line: exit status 2, nothing on stdout, one `cerastes: error:` line that holds the substring.
`native-ok` also compiles the file with Apple clang (clang on Linux, decision 0031)
and, when installed, GCC,
with -Wall -Wextra -Werror and no __CERASTES__; each compiler has an
anti-vacuity canary.  `// twin:` ties a must-fail test under
tests/annotations/negative/ to the positive test it was derived from.  Every
build/env.sh consumer checks that CERASTES_EDG_SRC selects the tree env.sh was
written for (decision 0005).  All of this is documented in tests/README.md.

A test passes only if the outcome matches exactly: every expected error is
reported with the expected category (and reason, if given) at the expected
line, and nothing else is reported; a golden test's output is identical to
its golden file and the front end exits with status 0.

The C++ library (record 0083 items 2 and 9).  build/env.sh names the installed libraries (CERASTES_CXX_LIBRARIES, the
driver's `--stdlib=` values, the default first).  A test of one library is tied to it by `// verify-options:
--stdlib=libc++|libstdc++|libstdc++-<N>`, only a C++ test (modes c++20 alone): where the table has no such row it is skipped
by name and counted.  `--compiler=<name>` (record 0083 item 3) names one of the stand-in compilers of
scripts/testdata/compiler_fixture that COMPILER_FIXTURE_LIBRARIES lists, by its name alone (never a compiler of the host);
the harness gives the driver its path, and the test is tied to the library that the fixture answers.  Its native-ok compilations read the tied library (clang with `-stdlib=` and, for a version,
`--gcc-install-dir=`; GCC only when the library is libstdc++ of its own major version).  `--stdlib=libc++` is the second
pass: only the C++ runs of the tests whose own text has an `#include <name>` without `.h` (tied tests never), each with
`--stdlib=libc++` on its `cerastes verify`, cerastes-fe or cpfe command, its native check with clang and libc++, its Viper in
build/libc++/vpr (not linted) and its run names `<test> [c++20, libc++]`.  A golden that names the library is kept per
library, `<test>.libc++.golden` and `<test>.libstdc++.golden` (with the mode before it where a test has several), read by
the C++ run of that library in place of `<test>.golden`; `--update-golden` writes the file of the library it ran.

`--update-golden` writes the golden files of the selected golden tests from
the current output instead of comparing.  A golden file is an expectation
(invariant 1 applies): regenerate it only for an intended change, review the
diff, and state the reason in the commit.  scripts/check.sh never uses it.

The walker's stdout must end with the line `end walk: <R> routines reported,
<U> routines with bodies in non-system files outside the primary file`; a run
without it (a crash, or a run that printed only diagnostics) fails whatever
the golden holds, and --update-golden never writes it.

A directory containing a file named `.harness-skip` is skipped, with all its
subdirectories, even when a file inside it is named on the command line.  The
marker holds a one-line reason, which is printed; a skipped directory is
counted as skipped, never as passed.  A file in a skipped directory that
starts with an `// expect:` header is a real test that would never run, and is
an error.  A marker is permitted only in the
directories listed in SKIP_ALLOWED (tests/differential/verifast); one anywhere
else is an error that names the file.

A file under a scanned directory whose suffix says C, C++ or Viper source but
is not a test suffix (.cc, .cxx, .c++, .CPP, .C, .hpp, .h, ...) would never
run, and is an error in normal runs and with --check-headers.  A `*.golden` file that no golden test
uses is an orphan and an error (in normal runs and with --check-headers).

With no path arguments the harness runs DEFAULT_PATHS: tests/ and the
documentation examples in doc/modules/ROOT/examples/ (every code example in
doc/ is a test; see tests/README.md).  Everything above, skip markers, orphan
goldens, unrecognized suffixes and header errors, applies to the doc examples
exactly as to tests/ (SKIP_ALLOWED has no doc path).  A default path that does
not exist is an error (exit 2) that names it, so a vanished examples directory
cannot silently drop the doc tests.  Paths named on the command line replace
the defaults.

A test under tests/long/<area>/ is a long-running test (decision 0057): it must start with
`// timeout: <seconds>` (301 to 3600), and no test elsewhere may have the line.  The harness passes
`--timeout=<seconds>` to its `cerastes verify` runs and gives each run that many seconds plus
LONG_RUN_SLACK_S of its own.  A run skips tests/long/ unless `--long` is given (`check.sh` passes it when
CERASTES_LONG=1) or a path inside tests/long/ is named on the command line; the summary counts the long
tests it skipped.  Their headers and twins are checked in every run, and the area rules (native-ok, both
modes, a must-fail twin) read tests/long/<area>/ like tests/<area>/.  The PR tier never selects a long test.

`--pr-base <ref>` runs the PR tier of CI (decision 0016 item 14): a test
that reaches Silicon (a `.vpr` test, or a `verified` or `error` test) runs
only when it changed since `git merge-base <ref> HEAD` (the working tree and
untracked files included), includes a helper header that changed, is a doc
example, or is in a fixed sample of 1 in PR_SAMPLE chosen by a hash of its
path; every other run (rejections, front-end and golden tests, native-ok
compilations) is made as usual.  The summary counts the Silicon runs left to
the full check, and `--expect-passed` counts them as passed.  An empty <ref>
(check.sh's default) is the full run.

When CERASTES_CI_PROFILE names a profile of scripts/ci_toolchains.toml (CI's
jobs set it; decision 0053 item 7), that profile's exclusions apply: an excluded
test (optionally one mode of it) still runs, and at least one of its runs must
fail; those runs are reported as DIVERGES with the profile's reason and count as
passed.  An excluded test none of whose runs fails is a failure ("remove the
exclusion"), so an exclusion cannot outlive its cause.  Unset, nothing is
excluded.

CERASTES_TIME_SCALE, an integer from 1 to 8, multiplies every time limit of the harness, for machines slower than
ours: CI's jobs set it (scripts/ci_toolchains.toml, `time_scale`; decision 0016), and no session sets it for its own
check.  Unset, every command and every limit is as if it did not exist.  Set, an ordinary verify run's command gets
`--timeout=<300 * scale>` when the scale is above 1, a long test's `// timeout:` is scaled the same way, the run names
the scale at its start, lists its slowest `cerastes verify` runs before its summary line and ends that line with
`, time scale <scale>`; any other value is a usage error (exit status 2).

`--time-limit-report FILE` (check.sh's keep-going mode, decision 0016) writes to FILE, at the end of the run, one line
per run that failed only because `cerastes verify` ended with the driver's Silicon time limit (exit status 3 and its
"Silicon did not finish within <n> seconds" line), named as the `FAIL` line names it (test and mode).  When at least
one run failed and every failed run is of that kind, the exit status is TIME_LIMIT_STATUS (75); every other status and
all output are as without the option.  FILE must be below build/ (anything else, `..` and links resolved, is a usage
error before anything is removed); it is removed at the start of the run and written atomically.

`--vpr-dir DIR` makes the run keep its Viper in DIR instead of build/vpr; DIR must be a directory named `vpr` under
build/, other than build/vpr and what is below it (check.sh runs the lost tests alone this way, so that build/vpr stays what its tests stage left).

The exit status is 1 if any test fails and 2 on usage or environment errors
(including when no test is selected).
"""

from __future__ import annotations

import argparse
import atexit
import concurrent.futures
import dataclasses
import datetime
import difflib
import functools
import hashlib
import os
import re
import shlex
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEST_SUFFIXES = {".vpr", ".c", ".cpp"}
GOLDEN_SUFFIX = ".golden"
# Suffixes (lower case) that mark a file as C/C++/Viper source.  A file under a
# scanned directory with one of these that is not in TEST_SUFFIXES (exactly,
# so `.CPP` and `.C` count) would silently never run: an error instead.
SOURCE_LIKE_SUFFIXES = {".c", ".cc", ".cp", ".cpp", ".cxx", ".c++", ".h", ".hh", ".hpp", ".inc",
                        ".def", ".tpp", ".txx", ".ixx", ".cppm", ".tbl",
                        ".hxx", ".h++", ".ipp", ".inl", ".tcc", ".i", ".ii", ".sil", ".vpr"}
SKIP_MARKER = ".harness-skip"
# The only directories where a skip marker is permitted, relative to ROOT.  A
# marker anywhere else is an error, so that nobody can turn a directory of
# real tests green by dropping a file into it.  Adding a directory here is a
# reviewed change (and needs a reason in the commit).
SKIP_ALLOWED = [Path("tests/differential/verifast")]
# What a run with no path arguments covers, relative to ROOT.  Documentation
# examples are tests: dropping the second entry would silently stop running
# them, so the harness self-test pins this constant and a run without paths.
DOC_EXAMPLES = Path("doc/modules/ROOT/examples")
DEFAULT_PATHS = (Path("tests"), DOC_EXAMPLES)
# The PR tier's fixed sample (decision 0016 item 14): 1 in PR_SAMPLE of the tests that reach Silicon.
PR_SAMPLE = 8
# A run of Silicon on a `.vpr` file.  Reaching the limit fails the test whatever it expects, so the limit only decides how long a loaded machine
# may take: VIR self-test cases that take about 100 s on a quiet machine passed 600 s on a loaded one.
SILICON_TIMEOUT_S = 1800
# The largest front-end test (the libc++ headers in the cerastes configuration) takes about 70 s of CPU, which a
# loaded machine stretches past 120 s; a hang still fails, after ten minutes.
FRONTEND_TIMEOUT_S = 600
VERIFY_TIMEOUT_S = 600
# Decision 0057: a verify test that needs more than the driver's 300 s is a long test, under LONG_DIR in its
# area's directory, with `// timeout: <seconds>` (LONG_TIMEOUT_MIN_S to LONG_TIMEOUT_MAX_S) in its header.  The
# harness passes `--timeout=<seconds>` to `cerastes verify` and allows the run that many seconds plus the slack
# (the driver stops Silicon at the limit; the slack is for the front end, the encoding and the driver's exit).
LONG_DIR = Path("tests/long")
LONG_TIMEOUT_MIN_S = 301
LONG_TIMEOUT_MAX_S = 3600
LONG_RUN_SLACK_S = 120
NATIVE_TIMEOUT_S = 300
# `--version` of a native compiler and `xcrun --show-sdk-path`
NATIVE_VERSION_TIMEOUT_S = 60
# The driver's own limit for Silicon (`cerastes verify --timeout`, src/driver/verify_main.cpp): the harness passes
# it, scaled, only when the time scale is above 1.
DRIVER_TIMEOUT_S = 300
# The time scale of a slow machine (decision 0016: CI's hosted runners have 3 and 4 cores, where several tests take
# about the driver's 300 s): every time limit of the harness is multiplied by it.  Unset, nothing changes.
TIME_SCALE_VARIABLE = "CERASTES_TIME_SCALE"
TIME_SCALE_MAX = 8
# With the variable set, a run lists this many of its slowest `cerastes verify` runs.
SLOWEST_RUNS_SHOWN = 10
JOBS_VARIABLE = "CERASTES_JOBS"
# The exit status of a run with `--time-limit-report` whose failed runs are all the driver's Silicon time limit
# (decision 0016; check.sh reads it).  EX_TEMPFAIL: nothing else in this script returns it.
TIME_LIMIT_STATUS = 75
# The line `cerastes verify` ends with when Silicon reaches `--timeout` (src/driver/pipeline.cpp), whole.
_DRIVER_TIME_LIMIT_RE = re.compile(r"cerastes: error: Silicon did not finish within [0-9]+ seconds \(--timeout\)")


def time_scale(environ: "dict[str, str] | os._Environ[str] | None" = None) -> int | None:
    """CERASTES_TIME_SCALE: None when unset, else an integer from 1 to TIME_SCALE_MAX.

    The variable is read from the shell (`os.environ`), never from build/env.sh.  Anything else, the empty string
    included, is a UsageError that names the variable and the allowed values: a typo must not leave a CI job with
    the unscaled limits, or with limits nobody asked for.
    """
    if environ is None:
        environ = os.environ
    value = environ.get(TIME_SCALE_VARIABLE)
    if value is None:
        return None
    if re.fullmatch(r"[1-9]", value) is None or int(value) > TIME_SCALE_MAX:
        raise UsageError(f"{TIME_SCALE_VARIABLE}={value!r} is not an integer from 1 to {TIME_SCALE_MAX} "
                         f"(unset it, or use a value like 4)")
    return int(value)


def default_jobs(environ: "dict[str, str] | os._Environ[str] | None" = None) -> int:
    """The default `-j`: CERASTES_JOBS if set, else half the CPUs (at least 1).

    The variable is read from the shell (`os.environ`), never from build/env.sh.  A value
    must be a positive decimal integer without sign, space or leading zero; anything else,
    the empty string included, is a UsageError that names the variable, because a typo that
    silently fell back to the CPU default would make a CI job count wrong without a trace.
    An explicit `-j` never calls this: it wins.
    """
    if environ is None:
        environ = os.environ
    value = environ.get(JOBS_VARIABLE)
    if value is None:
        return max(1, (os.cpu_count() or 2) // 2)
    if re.fullmatch(r"[1-9][0-9]*", value, re.ASCII) is None:
        raise UsageError(f"{JOBS_VARIABLE}={value!r} is not a positive integer "
                         f"(unset it, or use a value like 3; -j overrides it)")
    return int(value)


# The command that runs the cerastes front end; the mode option, the walker
# option and the test path are appended.  The self-test replaces it with a
# fake front end.
FE_COMMAND = [str(ROOT / "scripts" / "cerastes-fe.sh")]
WALK_OPTION = "--cerastes_walk"
# The command that runs `cerastes verify` (decision 0011); `verify`, the test
# path, `--std=<mode>` and `--keep-vpr=<path>` are appended.  None: the program
# named by CERASTES_VERIFY in build/env.sh (written by scripts/bootstrap.sh).
# The self-test replaces it with a fake verifier.
VERIFY_COMMAND: list[str] | None = None
# Where `--keep-vpr` output goes: <VPR_DIR>/<test path>.<mode>.vpr, and the
# `.map` next to it.  The directory is cleared by a run that selects a test
# that must produce Viper, and MANIFEST lists the files that run expects
# (one path relative to VPR_DIR per line), for scripts/lint_viper.py.
VPR_DIR = ROOT / "build" / "vpr"
VPR_MANIFEST = "MANIFEST"
# The first line of the manifest: `# run-id: <UTC time>-<hash of the file list>`, so
# that scripts/lint_viper.py can tell the files of this run from stale ones.
RUN_ID_PREFIX = "# run-id: "
STDERR_MARKER = "--- stderr ---"
# The walker's last stdout line.  Its presence proves the walk ran to the end,
# so a run that printed only diagnostics cannot match a golden by accident.
END_WALK_RE = re.compile(r"end walk: \d+ routines reported, \d+ routines with bodies "
                         r"in non-system files outside the primary file")
NO_NEWLINE_MARKER = "\\ No newline at end of stdout"

# Failing tests print at most this many problem lines unless -v is given.
MAX_PROBLEM_LINES = 60

# Language modes and the EDG options that select them.  The first mode listed
# for a suffix is its default.
MODE_OPTIONS = {"c++20": "--c++20", "c23": "--c23"}
# The same modes as `cerastes verify` spells them (decision 0011 item 2).
VERIFY_STD_OPTIONS = {"c++20": "--std=c++20", "c23": "--std=c23"}
DEFAULT_MODES = {".cpp": ["c++20"], ".c": ["c23"]}


class HeaderError(Exception):
    """A test file's expectation header is malformed."""


class UsageError(Exception):
    """Bad command line, test selection or environment (exit status 2)."""


# ---------------------------------------------------------------------------
# Expectation headers
# ---------------------------------------------------------------------------

@dataclasses.dataclass(frozen=True)
class ExpectedError:
    category: str
    reason: str | None  # None: any reason
    line: int
    file: str | None = None  # a repository-relative header; None: the test file

    def __str__(self) -> str:
        reason = f":{self.reason}" if self.reason else ""
        where = f"{self.file}:" if self.file else ""
        return f"{self.category}{reason} @ {where}L{self.line}"


@dataclasses.dataclass(frozen=True)
class ExpectedDiag:
    """One `frontend-error`/`frontend-warning` line."""
    severity: str  # "error" or "warning"
    tag: str  # an EDG diagnostic tag, or `cerastes-<tag>`
    line: int
    file: str | None = None  # a repository-relative header (rejected tests); None: the test file
    # `rejected <tag> @ none`: the error is printed with no position (a macro of the command line, decision 0011 item 4);
    # it matches only a diagnostic that has no file, and `line` is 0
    positionless: bool = False

    def __str__(self) -> str:
        if self.positionless:
            return f"{self.tag} @ none"
        where = f"{self.file}:" if self.file else ""
        return f"{self.tag} @ {where}L{self.line}"


@dataclasses.dataclass(frozen=True)
class ExpectedNote:
    """`// expect: internal-note <message> @ L<n>` (decision 0088 item 2c): one internal check that the driver reports as a
    note beside the test's errors, by line of the test file and by the row's whole message."""

    message: str
    line: int

    def __str__(self) -> str:
        return f"internal-note {self.message} @ L{self.line}"


@dataclasses.dataclass
class Expectation:
    # "verified", "error", "rejected", "frontend-ok", "frontend-diag" (any
    # frontend-error/-warning lines), "frontend-refused", "driver-refused" or "golden".  The
    # diagnostics of a "rejected" test are in `diags` (all errors), as for a
    # frontend-error test.
    kind: str
    errors: list[ExpectedError]
    modes: list[str]
    diags: list[ExpectedDiag] = dataclasses.field(default_factory=list)
    native_ok: bool = False
    twin: str | None = None
    twin_exempt: str | None = None  # the reason, for a positive test with no must-fail twin
    refused: str | None = None  # frontend-refused, driver-refused: a substring of the refusal message
    fe_options: list[str] = dataclasses.field(default_factory=list)  # cerastes-fe-options
    c_only: str | None = None  # `// c-only: <reason>`: a .c test that does not run in c++20
    # `// mode: ...; platform: macos|linux` (decision 0031): a test of one platform's system headers by design,
    # run only there and reported as skipped elsewhere
    platform: str | None = None
    # `// verify-options: --strict-init`: options added to the `cerastes verify` command line of a
    # verified, error or rejected test (each one of VERIFY_OPTIONS_ALLOWED)
    verify_options: list[str] = dataclasses.field(default_factory=list)
    # `// timeout: <seconds>` (decision 0057): the long-running test's own limit for `cerastes verify`, passed
    # as `--timeout=<seconds>`; None for every other test.  A field of its own: `verify_options` is forwarded
    # by scripts/mutate.py and scripts/regen_vpr.py, which must not pass a limit.
    timeout: int | None = None
    # every mode the header names, when a run takes only some of them (the second pass takes c++20): a golden is named by
    # the header's list, not by the run's.  None: `modes` is the header's list.
    all_modes: list[str] | None = None
    internal_notes: list[ExpectedNote] = dataclasses.field(default_factory=list)


# Kinds that stand alone: each must be the only outcome line of its test
# (`native-ok`, which accompanies an outcome, may be added to it).
_SOLE_KINDS = ("verified", "frontend-ok", "golden")

_EXPECT_RE = re.compile(r"^//\s*expect:\s*(.*?)\s*$")
_MODE_RE = re.compile(r"^//\s*mode:\s*(.*?)\s*$")
_TWIN_RE = re.compile(r"^//\s*twin:\s*(.*?)\s*$")
_TWIN_EXEMPT_RE = re.compile(r"^//\s*twin-exempt:\s*(.*?)\s*$")
_FE_OPTIONS_RE = re.compile(r"^//\s*cerastes-fe-options:\s*(.*?)\s*$")
_C_ONLY_RE = re.compile(r"^//\s*c-only:\s*(.*?)\s*$")
_VERIFY_OPTIONS_RE = re.compile(r"^//\s*verify-options:\s*(.*?)\s*$")
_TIMEOUT_RE = re.compile(r"^//\s*timeout:\s*(.*?)\s*$")
# A leading-block line that nearly spells the directive (`// verify-option:`, `// verify options:`, `// Verify-Options:`) is a
# comment to every other rule, so a strict-mode test with a misspelt line would pass without its option: it is a header error.
_VERIFY_OPTIONS_NEAR_RE = re.compile(r"^//\s*verify[-_ ]?options?\b", re.IGNORECASE)
# The options a `// verify-options:` line may name: a closed list, like VERIFY_WARNING_TAGS, so that a
# misspelling is a header error and a new driver option is added here with its self-test.
# `--cerastes_verify_selftest=vlibc_source_fixture` (record 0075 item 15) is one of the two self-test hooks a test may name: it is
# additive (it does not replace the hook scripts/regen_vpr.py appends) and reads one compiled-in directory, tests/vlibc/negative,
# as a second vlibc source directory, so the must-fail twins there are verified as vlibc's own sources; the driver refuses a
# file outside that directory (exit 2).  `--cerastes_verify_selftest=system_fixture` (record 0075 item 10 (l)) is the other: also
# additive, it makes one compiled-in directory, scripts/testdata/system_fixture/include, a system directory, so that tests can hold
# system headers of shapes no header cerastes reads has.  Every other hook stays out of the list: a test never names it.
SYSTEM_FIXTURE_OPTION = "--cerastes_verify_selftest=system_fixture"
SYSTEM_FIXTURE_DIR = ROOT / "scripts" / "testdata" / "system_fixture" / "include"
VERIFY_OPTIONS_ALLOWED = ("--strict-init", "--strict-owner", "--cerastes_verify_selftest=vlibc_source_fixture",
                          SYSTEM_FIXTURE_OPTION)
# `--stdlib=<library>` in `// verify-options:` ties a C++ test to one C++ library (record 0083 items 2 and 9): a pattern, not a
# list, because the installed versions are a fact of the host.  The words are the driver's.
STDLIB_OPTION = "--stdlib="
STDLIB_VALUE_RE = re.compile(r"^(?:libc\+\+|libstdc\+\+(?:-[1-9][0-9]*)?)\Z", re.ASCII)
LIBRARY_FAMILIES = ("libc++", "libstdc++")
# build/env.sh: the `--stdlib=` values of the installed rows, space-separated, the default first; each row's include list is in
# CERASTES_CXX_LIBRARY_<ID>_INCLUDES
STDLIB_TABLE_VARIABLE = "CERASTES_CXX_LIBRARIES"
# `--compiler=<name>` in `// verify-options:` (record 0083 item 3): <name> is a stand-in compiler of this directory, never a
# compiler of the host.  The names a header may give, each with the library that it answers over the table of build/env.sh:
# the test is tied to it (an explicit `--stdlib=` beside it wins).  A fixture that only scripts/test_compiler_option.py runs
# is not listed.
COMPILER_OPTION = "--compiler="
COMPILER_FIXTURE_DIR = ROOT / "scripts" / "testdata" / "compiler_fixture"
COMPILER_FIXTURE_LIBRARIES = {"gxx_like": "libstdc++", "clangxx_libcxx_like": "libc++", "wrong_sysroot": "libstdc++",
                              "wrong_debug": "libstdc++"}
# the library of the second pass (`--stdlib=` of this harness)
PASS_LIBRARY = "libc++"
# the pass keeps its Viper apart: scripts/lint_viper.py reads build/vpr, and the pass's files are not linted
PASS_VPR_DIR = ROOT / "build" / PASS_LIBRARY / "vpr"
# A macro definition `-D<name>[(<params>)][=<value>]` (record 0074 item 18: a macro that carries `__COUNTER__` or `_Pragma`
# from the command line): the name, the optional parameter list of identifiers (no spaces: `-D'X(m)=_Pragma(#m)'`) and the
# optional value attached to the word, as in the driver's usage text.  A `-D <name>` with a space, a `-U` and `-D__CERASTES__`
# (the driver refuses it too) are not allowed; a macro is named once.  The value is whatever follows the first `=` (quotes and
# spaces reach the driver through `shlex` quoting).
VERIFY_DEFINE_RE = re.compile(r"^-D([A-Za-z_][A-Za-z0-9_]*)"
                              r"(\((?:[A-Za-z_][A-Za-z0-9_]*(?:,[A-Za-z_][A-Za-z0-9_]*)*)?\))?(?:=(.*))?$")
VERIFY_DEFINE_REFUSED = ("__CERASTES__",)
# The platforms of `; platform:` on a `// mode:` line, and the one this harness runs on (decision 0031).
PLATFORMS = ("macos", "linux")
HOST_PLATFORM = "macos" if sys.platform == "darwin" else "linux"
_PLATFORM_RE = re.compile(r"^platform:\s*(\S+)$")
# the same suffix on a `// c-only:` line, whose reason may hold a `;` of its own
_C_ONLY_PLATFORM_RE = re.compile(r"^(?P<reason>.*?);\s*platform:\s*(?P<platform>\S+)$")
_REFUSED_FE_RE = re.compile(r"^frontend-refused\s+(?P<substring>\S.*)$")
# `driver-refused <substring>`: `cerastes verify` refuses the command line (exit status 2) with one `cerastes: error:` line
# that holds <substring>
_REFUSED_DRIVER_RE = re.compile(r"^driver-refused\s+(?P<substring>\S.*)$")
DRIVER_ERROR_PREFIX = "cerastes: error: "
# `@ L<n>` is a line of the test file; `@ <repository-relative file>:L<n>` a line of a
# user header the test includes (decision 0011 item 4: headers are verified too).
_AT = (r"\s+@\s+(?:(?P<file>[A-Za-z0-9_][A-Za-z0-9_./+-]*):)?L(?P<line>[1-9][0-9]*)$")
# The whole message of the internal row, exact, and a line of the test file (decision 0088 item 2c).
_INTERNAL_NOTE_RE = re.compile(r"^internal-note\s+(?P<message>\S.*?)\s+@\s+L(?P<line>[1-9][0-9]*)$")
_ERROR_RE = re.compile(
    r"^error\s+(?P<category>[a-z][a-z0-9-]*)(?::(?P<reason>[a-z][a-z0-9.-]*))?" + _AT)
# An EDG tag is [A-Za-z0-9_]+ (some start with a digit, some have capitals);
# a cerastes back-end diagnostic is `cerastes-<tag>`.  Whether the tag exists is
# checked against the tables by validate_diag_tags (it needs the build).
_DIAG_TAG = r"(?:cerastes-[a-z0-9_]+(?:-[a-z0-9_]+)*|[A-Za-z0-9_]+)"
_REJECTED_RE = re.compile(r"^rejected\s+(?P<tag>" + _DIAG_TAG + r")" + _AT)
# `rejected <tag> @ none`: one error the driver prints with no position (no file, no line): a macro defined on the command
# line has none.  The only form that names such an error; without it a position-less error is an unexpected one.
_REJECTED_NONE_RE = re.compile(r"^rejected\s+(?P<tag>" + _DIAG_TAG + r")\s+@\s+none$")
_DIAG_RE = re.compile(r"^frontend-(?P<severity>error|warning)\s+(?P<tag>" + _DIAG_TAG
                      + r")\s+@\s+L(?P<line>[1-9][0-9]*)$")
CERASTES_TAG_PREFIX = "cerastes-"
# The EDG warnings a `verified` or `error` test may list (decision 0025 item 4, owner question 31).  A
# closed list: a warning in a verified program is otherwise a finding to fix, never to list.  #187
# fires on `a && (y = 2);`, a shape that every compiler accepts silently and that cerastes verifies.
# #170 (`pointer_outside_base_object`, "pointer points outside of underlying object") fires on a constant
# offset past the end of an array (`g + 5` over `int g[4]`, `a + 4 - 2` over `int a[4]`), a form that clang and
# GCC accept silently at every tier and that cerastes reads as the bound row of record 0065 item 2 (question 480).
# `bad_return_value_type` (C only; record 0078 item 3, question 1522) is C's warning for a `return` that takes `const`
# off a pointer's pointee, a conversion cerastes reads since S15; `error` tests of what follows from it list it too.
VERIFY_WARNING_TAGS = frozenset({"assign_where_compare_meant", "pointer_outside_base_object", "bad_return_value_type"})
# The warnings of VERIFY_WARNING_TAGS that no ordinary compiler lets through -Werror: a `c-only` positive test that
# lists one is not `native-ok` (policy_problem).
NATIVE_REFUSED_WARNING_TAGS = frozenset({"bad_return_value_type"})

# The categories of `// expect: error <category> @ L<n>` in a C or C++ test:
# the table of decision 0011 item 10, which the driver, this harness, the
# error-messages page and the tests share.  Adding one changes all of them (a
# self-test compares this set with the decision record, tests/README.md and the
# error-messages page).
DRIVER_CATEGORIES = frozenset({
    "precondition", "postcondition", "check", "invariant-entry", "invariant-preserved",
    "overflow", "division-by-zero", "shift", "conversion", "missing-return", "termination",
    "noreturn", "uninitialized", "null-dereference", "permission", "lifetime",
    "pointer-comparison", "unsequenced", "invalid-free", "leak", "out-of-bounds", "fold", "function-type"})
# Record 0076 item 5 (question 720): an error inside a branch of a dispatcher has the category `function-type`, at the
# conversion of the implementer, and its message is "`f` does not satisfy `K`: [<category>] <the row's own message>".  A
# C or C++ test names the row's own category (`error function-type:<row category> @ L<n>`), so that the must-fail twins of
# one conversion are told apart.  The plain form is a header error, and so is the bracket form on any other category.
FUNCTION_TYPE = "function-type"
FUNCTION_TYPE_ROWS = DRIVER_CATEGORIES - {FUNCTION_TYPE}
# Anchored on the backquotes, never on the first bracket: a name may not hold a backquote, a type may hold brackets.
_FUNCTION_TYPE_RE = re.compile(r"^`[^`]+` does not satisfy `[^`]+`: \[(?P<row>[a-z][a-z-]*)\] \S")


def function_type_row(message: str) -> str | None:
    """The row category in the message of a `function-type` error (record 0076 item 5), or None when the message does not
    have the grammar or names no row category."""
    m = _FUNCTION_TYPE_RE.match(message)
    return m.group("row") if m is not None and m.group("row") in FUNCTION_TYPE_ROWS else None
# The outcomes whose test runs `cerastes verify` (when it is a C or C++ file).
VERIFY_KINDS = ("verified", "error", "rejected")
# A `driver-refused` test runs `cerastes verify` too and takes `verify-options:`, but its outcome is no verdict about the
# program: the driver refuses the command line.  VERIFY_KINDS is the three verdicts; DRIVER_RUN_KINDS every run of the driver.
DRIVER_REFUSED_KIND = "driver-refused"
DRIVER_RUN_KINDS = (*VERIFY_KINDS, DRIVER_REFUSED_KIND)
# The outcomes of a long-running test (decision 0057): a run that reaches Silicon.  A `rejected` test stops in the
# front end, so a limit for Silicon means nothing there.
LONG_KINDS = ("verified", "error")

# Outcomes that count as "positive" for the native-ok policy and for twins.
POSITIVE_KINDS = ("golden", "verified")
# Positive tests under these directories (relative to ROOT), and any positive
# test that includes <cerastes.h>, must carry `// expect: native-ok`.
NATIVE_POLICY_DIRS = (Path("tests/annotations"),
                      Path("tests/scalar"),
                      Path("tests/memory"),
                      Path("tests/vlibc"),
                      Path("doc/modules/ROOT/examples/annotations"),
                      Path("doc/modules/ROOT/examples/ordinary-compilers"),
                      # the examples of the M3 pages (verifying, error messages, integer
                      # semantics): positives build with ordinary compilers too
                      Path("doc/modules/ROOT/examples/verifying"),
                      Path("doc/modules/ROOT/examples/error-messages"),
                      Path("doc/modules/ROOT/examples/integer-semantics"),
                      # the Memory and ownership page (decision 0032)
                      Path("doc/modules/ROOT/examples/memory"),
                      # the tutorial and the developer guide (decision 0049)
                      Path("doc/modules/ROOT/examples/tutorial"),
                      Path("doc/modules/ROOT/examples/dev"))
NEGATIVE_DIR = Path("tests/annotations/negative")
SCALAR_NEGATIVE_DIR = Path("tests/scalar/negative")
MEMORY_NEGATIVE_DIR = Path("tests/memory/negative")
VLIBC_NEGATIVE_DIR = Path("tests/vlibc/negative")
# Every directory of must-fail twins; a test under one needs `twin:` and must
# expect an error.
NEGATIVE_DIRS = (NEGATIVE_DIR, SCALAR_NEGATIVE_DIR, MEMORY_NEGATIVE_DIR, VLIBC_NEGATIVE_DIR)
# The twin rule of invariant 2 in the other direction, per area: every
# positive test under the first directory (outside the second) is the `twin:`
# of a test under the second, or says why not with `twin-exempt:`.
TWIN_AREAS = ((Path("tests/annotations"), NEGATIVE_DIR),
              (Path("tests/scalar"), SCALAR_NEGATIVE_DIR),
              (Path("tests/memory"), MEMORY_NEGATIVE_DIR),
              (Path("tests/vlibc"), VLIBC_NEGATIVE_DIR))
# In these areas a positive test needs a twin that expects an `error` (a runtime
# verification failure of the encoding rule it exercises): a `rejected` twin shows
# that a construct is refused, not that the rule is checked, so it does not count.
ERROR_TWIN_AREAS = (Path("tests/scalar"), Path("tests/memory"), Path("tests/vlibc"))
_CERASTES_H_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]cerastes\.h[>"]', re.MULTILINE)


# The files that may carry an `expect: internal-note` line (decision 0088 item 2c), each with the record's entry (item 2e)
# that it tests.  An internal note says that an internal check of cerastes failed, so a test that lists one is written only for
# such an entry: any other file with the line fails the run and --check-headers, and so does a listed file without one (a
# line cannot leave its test unseen).  A new entry needs a record that names it, and its line here.
INTERNAL_NOTE_FILES: dict[str, str] = {
    "tests/memory/negative/reads_beside_range_loop_write_wrong.c":
        "E10: a write through a `reads` element beside a second range, in a loop",
    "tests/memory/negative/guarded_second_owns_other_guard_wrong.c":
        "E11: an `ensures` atom under another guard than its `requires` partner's",
    "tests/memory/negative/pass_through_untied_wrong.c":
        "E12: a pass-through without its tie (question 2342: known cost, the way out is the tie)",
    "tests/memory/negative/return_member_past_range_wrong.c":
        "E13: `return &p[3].x;` past the range",
    "tests/memory/negative/call_member_address_past_range_wrong.c":
        "E13: a member of an element past the range passed to a call",
    "tests/memory/negative/fnptr_result_after_fill_untied_wrong.c":
        "E14, second form (a declared-only function): the contract returns `*b->pp` without the tie",
    "tests/memory/negative/forall_ensures_without_atom_wrong.c":
        "E23: a quantified `ensures` that no atom holds (a contract without a `requires`)",
    "tests/memory/negative/forall_ensures_off_range_wrong.c":
        "E23: a quantified `ensures` that no atom holds (beside a `reads_range` of the `requires`)",
    "tests/memory/negative/requires_count_unheld_wrong.c":
        "E24: an unheld `*n` in a `requires`",
}


def header_file(file: str | None, lineno: int, suffix: str) -> str | None:
    """The file of `@ <file>:L<n>` after its checks: C and C++ tests only, a
    repository-relative path without `..` or `.` components, normalized."""
    if file is None:
        return None
    if suffix == ".vpr":
        raise HeaderError(f"L{lineno}: `@ <file>:L<n>` does not apply to .vpr files")
    parts = file.split("/")
    if "" in parts or "." in parts or ".." in parts or file != os.path.normpath(file):
        raise HeaderError(f"L{lineno}: `{file}` must be a normalized repository-relative path "
                          "(no `..`, `.` or empty components)")
    return file


def parse_header(text: str, suffix: str) -> Expectation:
    """Parse the expectation header of a test file with the given suffix.

    This checks the syntax and the combination rules; the rules that need the
    file's place in the tree (the native-ok policy, `twin:`) are in
    read_header, and the diagnostic tags are validated by validate_diag_tags.
    """
    expects: list[tuple[int, str]] = []
    twins: list[tuple[int, str]] = []
    exempts: list[tuple[int, str]] = []
    fe_options_lines: list[tuple[int, str]] = []
    c_only_lines: list[tuple[int, str]] = []
    verify_options_lines: list[tuple[int, str]] = []
    timeout_lines: list[tuple[int, str]] = []
    modes: list[str] = []
    platforms: list[str] = []
    in_header = True
    for lineno, raw in enumerate(text.splitlines(), start=1):
        line = raw.strip()
        if in_header and (not line or line.startswith("//")):
            if m := _EXPECT_RE.match(line):
                expects.append((lineno, m.group(1)))
            elif m := _MODE_RE.match(line):
                listed, sep, rest = m.group(1).partition(";")
                if sep:
                    pm = _PLATFORM_RE.match(rest.strip())
                    if pm is None or pm.group(1) not in PLATFORMS:
                        raise HeaderError(f"L{lineno}: after `;` a `mode:` line takes only `platform: "
                                          + "|".join(PLATFORMS) + "`")
                    platforms.append(pm.group(1))
                modes.extend(s.strip() for s in listed.split(","))
            elif m := _TWIN_RE.match(line):
                twins.append((lineno, m.group(1)))
            elif m := _TWIN_EXEMPT_RE.match(line):
                exempts.append((lineno, m.group(1)))
            elif m := _FE_OPTIONS_RE.match(line):
                fe_options_lines.append((lineno, m.group(1)))
            elif m := _VERIFY_OPTIONS_RE.match(line):
                verify_options_lines.append((lineno, m.group(1)))
            elif m := _TIMEOUT_RE.match(line):
                timeout_lines.append((lineno, m.group(1)))
            elif _VERIFY_OPTIONS_NEAR_RE.match(line):
                raise HeaderError(f"L{lineno}: `{line}` looks like the `// verify-options:` directive but is not exactly "
                                  "that (a misspelt line is a comment, and the test would run without its options)")
            elif m := _C_ONLY_RE.match(line):
                body = m.group(1)
                if pm := _C_ONLY_PLATFORM_RE.match(body):
                    if pm.group("platform") not in PLATFORMS:
                        raise HeaderError(f"L{lineno}: `platform:` takes " + " or ".join(PLATFORMS))
                    platforms.append(pm.group("platform"))
                    body = pm.group("reason")
                c_only_lines.append((lineno, body))
            continue
        in_header = False
        if (_EXPECT_RE.match(line) or _MODE_RE.match(line) or _TWIN_RE.match(line)
                or _TWIN_EXEMPT_RE.match(line) or _FE_OPTIONS_RE.match(line)
                or _C_ONLY_RE.match(line) or _VERIFY_OPTIONS_RE.match(line) or _TIMEOUT_RE.match(line)):
            raise HeaderError(f"L{lineno}: expect:/mode:/twin:/twin-exempt:/c-only:/"
                              "cerastes-fe-options:/verify-options:/timeout: lines must be in the leading "
                              "comment block")

    if not expects:
        raise HeaderError("no `// expect:` line in the leading comment block")

    errors: list[ExpectedError] = []
    diags: list[ExpectedDiag] = []
    kinds: set[str] = set()
    refused = None
    native_ok = False
    fe_error_lines = False  # a `frontend-error` line (a `frontend-warning` may accompany `rejected`)
    notes: list[ExpectedNote] = []
    for lineno, body in expects:
        if body == "native-ok":
            if suffix == ".vpr":
                raise HeaderError(f"L{lineno}: `expect: native-ok` does not apply to "
                                  ".vpr files")
            if native_ok:
                raise HeaderError(f"L{lineno}: more than one `expect: native-ok` line")
            native_ok = True
        elif body in _SOLE_KINDS:
            kinds.add(body)
        elif m := _INTERNAL_NOTE_RE.match(body):
            if suffix == ".vpr":
                raise HeaderError(f"L{lineno}: `expect: internal-note` does not apply to .vpr files (no driver runs there)")
            note = ExpectedNote(m.group("message"), int(m.group("line")))
            if note in notes:
                raise HeaderError(f"L{lineno}: `expect: {body}` is listed twice; the driver prints a note once "
                                  "(record 0088 item 2c)")
            notes.append(note)
        elif m := _ERROR_RE.match(body):
            kinds.add("error")
            category, reason = m.group("category"), m.group("reason")
            if suffix == ".vpr":
                if category not in VIPER_CATEGORIES:
                    raise HeaderError(f"L{lineno}: unknown Viper error category "
                                      f"`{category}`")
                if reason is not None and reason not in VIPER_REASONS:
                    raise HeaderError(f"L{lineno}: unknown Viper error reason "
                                      f"`{reason}`")
            else:
                if category not in DRIVER_CATEGORIES:
                    raise HeaderError(
                        f"L{lineno}: unknown error category `{category}` for a C or C++ "
                        "test (known: " + ", ".join(sorted(DRIVER_CATEGORIES)) + ")")
                if category == FUNCTION_TYPE:
                    if reason is None:
                        raise HeaderError(f"L{lineno}: a `{FUNCTION_TYPE}` error names the row it fails at: `error "
                                          f"{FUNCTION_TYPE}:<row category> @ L<n>` (record 0076 item 5)")
                    if reason not in FUNCTION_TYPE_ROWS:
                        raise HeaderError(f"L{lineno}: `{reason}` is no row category of a `{FUNCTION_TYPE}` error "
                                          "(known: " + ", ".join(sorted(FUNCTION_TYPE_ROWS)) + ")")
                elif reason is not None:
                    raise HeaderError(f"L{lineno}: `:{reason}` applies to .vpr tests only (and to "
                                      f"`{FUNCTION_TYPE}`); the driver's errors have a category, not a Viper reason")
            errors.append(ExpectedError(category, reason, int(m.group("line")),
                                        header_file(m.group("file"), lineno, suffix)))
        elif m := _DIAG_RE.match(body):
            kinds.add("frontend-diag")
            if m.group("severity") == "error":
                fe_error_lines = True
            diags.append(ExpectedDiag(m.group("severity"), m.group("tag"),
                                      int(m.group("line"))))
        elif m := _REFUSED_FE_RE.match(body):
            kinds.add("frontend-refused")
            if refused is not None:
                raise HeaderError(f"L{lineno}: more than one `frontend-refused` line")
            refused = m.group("substring")
        elif m := _REFUSED_DRIVER_RE.match(body):
            kinds.add("driver-refused")
            if refused is not None:
                raise HeaderError(f"L{lineno}: more than one refusal line")
            refused = m.group("substring")
        elif m := _REJECTED_RE.match(body):
            kinds.add("rejected")
            diags.append(ExpectedDiag("error", m.group("tag"), int(m.group("line")),
                                      header_file(m.group("file"), lineno, suffix)))
        elif m := _REJECTED_NONE_RE.match(body):
            kinds.add("rejected")
            diags.append(ExpectedDiag("error", m.group("tag"), 0, None, True))
        else:
            raise HeaderError(f"L{lineno}: cannot parse `expect: {body}`")
    if kinds - {"frontend-diag"} in ({"rejected"}, {"verified"}, {"error"}) \
            and "frontend-diag" in kinds and not fe_error_lines:
        # `frontend-warning` lines of a `rejected`, `verified` or `error` test: the front-end
        # warnings that the run is expected to print (the multiset of (tag, line) must match
        # exactly).  A `frontend-error` line cannot accompany them (it is its own kind).
        kinds -= {"frontend-diag"}
        if kinds != {"rejected"}:
            for d in diags:
                if d.tag not in VERIFY_WARNING_TAGS:
                    raise HeaderError(
                        f"`frontend-warning {d.tag}` is not allowed in a `verified` or `error` test "
                        "(allowed: " + ", ".join(sorted(VERIFY_WARNING_TAGS)) + "); fix the warning, "
                        "or ask for the tag to be added to VERIFY_WARNING_TAGS with a decision")
    # A note is printed only beside errors, so its line stands only beside `error` lines: not alone, not beside `verified`,
    # `rejected`, `golden` or a front-end expectation (decision 0088 item 2c).
    if notes and kinds != {"error"}:
        raise HeaderError("`expect: internal-note` stands only beside `expect: error` lines (decision 0088 item 2c)")
    if not kinds:
        raise HeaderError("`expect: native-ok` accompanies an outcome (golden, "
                          "frontend-error, ...); it is not a test by itself")
    if len(kinds) != 1:
        raise HeaderError("expectations mix " + ", ".join(sorted(kinds)) +
                          "; a test has exactly one kind of outcome")
    (kind,) = kinds
    if kind in _SOLE_KINDS and len(expects) - native_ok - len(diags) != 1:
        # (`diags` holds only `frontend-warning` lines here: any other mix was refused above)
        raise HeaderError(f"`expect: {kind}` must be the only outcome line")

    twin = None
    if twins:
        if len(twins) != 1:
            raise HeaderError(f"L{twins[1][0]}: more than one `twin:` line")
        lineno, twin = twins[0]
        if suffix == ".vpr":
            raise HeaderError(f"L{lineno}: `twin:` does not apply to .vpr files")
        parts = Path(twin).parts
        if (not twin or " " in twin or twin.startswith("/") or ".." in parts
                or Path(twin).suffix not in TEST_SUFFIXES):
            raise HeaderError(f"L{lineno}: `twin: {twin}` must be a repository-relative "
                              "path of a test file (" + ", ".join(sorted(TEST_SUFFIXES))
                              + ") without `..`")

    fe_options: list[str] = []
    if fe_options_lines:
        if kind != "frontend-refused":
            raise HeaderError(f"L{fe_options_lines[0][0]}: `cerastes-fe-options:` is only valid "
                              "with `expect: frontend-refused`")
        if len(fe_options_lines) != 1:
            raise HeaderError(f"L{fe_options_lines[1][0]}: more than one `cerastes-fe-options:` "
                              "line")
        lineno, text = fe_options_lines[0]
        try:
            fe_options = shlex.split(text)
        except ValueError as err:
            raise HeaderError(f"L{lineno}: cannot read the options: {err}") from None
        if not fe_options or any(not o.startswith("-") for o in fe_options):
            raise HeaderError(f"L{lineno}: `cerastes-fe-options:` takes one or more options "
                              "(each starting with `-`; the test file is added by the harness)")
    if kind == "frontend-refused":
        if not fe_options_lines:
            raise HeaderError("`expect: frontend-refused` needs a `// cerastes-fe-options:` line")
        if native_ok:
            raise HeaderError("`expect: frontend-refused` cannot be combined with `native-ok`")
        if modes:
            raise HeaderError("`mode:` does not apply to `expect: frontend-refused` (the "
                              "options replace the mode option)")
        if suffix == ".vpr":
            raise HeaderError("`expect: frontend-refused` does not apply to .vpr files")

    if kind == "driver-refused":
        if suffix == ".vpr":
            raise HeaderError("`expect: driver-refused` does not apply to .vpr files")
        if not verify_options_lines:
            raise HeaderError("`expect: driver-refused` needs a `// verify-options:` line: what the driver refuses")
        if native_ok or diags or len(expects) != 1:
            raise HeaderError("`expect: driver-refused` must be the only outcome line (no `native-ok`, no warning: the "
                              "driver stops before it reads the program)")

    verify_options: list[str] = []
    if verify_options_lines:
        lineno, text = verify_options_lines[0]
        if kind not in DRIVER_RUN_KINDS or suffix == ".vpr":
            raise HeaderError(f"L{lineno}: `verify-options:` is only valid with `expect: "
                              + "`, `expect: ".join(DRIVER_RUN_KINDS) + "` in a .c or .cpp test (it "
                              "adds options to the `cerastes verify` command line)")
        if len(verify_options_lines) != 1:
            raise HeaderError(f"L{verify_options_lines[1][0]}: more than one `verify-options:` line")
        try:
            verify_options = shlex.split(text)
        except ValueError as err:
            raise HeaderError(f"L{lineno}: cannot read the options: {err}") from None
        if not verify_options:
            raise HeaderError(f"L{lineno}: `verify-options:` takes one or more options")
        for option in verify_options:
            if option == "--timeout" or option.startswith("--timeout="):
                raise HeaderError(f"L{lineno}: `verify-options:` does not set `{option}`: the limit of a "
                                  "long-running test is its `// timeout: <seconds>` line (decision 0057)")
            define = VERIFY_DEFINE_RE.match(option)
            if define is not None:
                if define.group(1) in VERIFY_DEFINE_REFUSED:
                    raise HeaderError(f"L{lineno}: `verify-options:` does not allow `{option}`: the driver defines "
                                      f"`{define.group(1)}` itself and refuses a definition of it")
                continue
            if option.startswith(STDLIB_OPTION) and STDLIB_VALUE_RE.match(option[len(STDLIB_OPTION):]):
                continue
            if option.startswith(COMPILER_OPTION):
                name = option[len(COMPILER_OPTION):]
                if name not in COMPILER_FIXTURE_LIBRARIES or not (COMPILER_FIXTURE_DIR / name).is_file():
                    raise HeaderError(f"L{lineno}: `verify-options:` does not allow `{option}`: `{COMPILER_OPTION}` takes "
                                      f"the name of a stand-in compiler of {rel(COMPILER_FIXTURE_DIR)} that "
                                      "COMPILER_FIXTURE_LIBRARIES lists (" + ", ".join(sorted(COMPILER_FIXTURE_LIBRARIES))
                                      + "), never a path or a compiler of the host")
                continue
            if option not in VERIFY_OPTIONS_ALLOWED:
                raise HeaderError(f"L{lineno}: `verify-options:` does not allow `{option}` "
                                  "(allowed: " + ", ".join(VERIFY_OPTIONS_ALLOWED) + ", `-D<name>[=<value>]` and "
                                  "`--stdlib=libc++|libstdc++|libstdc++-<N>`, `--compiler=<fixture>`; "
                                  "VERIFY_OPTIONS_ALLOWED in scripts/run_tests.py)")
        if len(set(verify_options)) != len(verify_options):
            raise HeaderError(f"L{lineno}: `verify-options:` names an option twice")
        defined = [m.group(1) for m in map(VERIFY_DEFINE_RE.match, verify_options) if m is not None]
        if len(set(defined)) != len(defined):
            raise HeaderError(f"L{lineno}: `verify-options:` defines a macro twice")
        if sum(1 for o in verify_options if o.startswith(STDLIB_OPTION)) > 1:
            raise HeaderError(f"L{lineno}: `verify-options:` names two libraries")
        if sum(1 for o in verify_options if o.startswith(COMPILER_OPTION)) > 1:
            raise HeaderError(f"L{lineno}: `verify-options:` names two compilers")
        # the driver gets the fixture's path: a name without `/` is looked for on PATH
        verify_options = [COMPILER_OPTION + str(COMPILER_FIXTURE_DIR / o[len(COMPILER_OPTION):])
                          if o.startswith(COMPILER_OPTION) else o for o in verify_options]

    timeout: int | None = None
    if timeout_lines:
        lineno, text = timeout_lines[0]
        if len(timeout_lines) != 1:
            raise HeaderError(f"L{timeout_lines[1][0]}: more than one `timeout:` line")
        if kind not in LONG_KINDS or suffix == ".vpr":
            raise HeaderError(f"L{lineno}: `timeout:` is only valid with `expect: "
                              + "`, `expect: ".join(LONG_KINDS) + "` in a .c or .cpp test (it is the limit "
                              "of the `cerastes verify` run of a long-running test, decision 0057)")
        if re.fullmatch(r"[1-9][0-9]*", text, re.ASCII) is None:
            raise HeaderError(f"L{lineno}: `timeout: {text}` is not a whole number of seconds "
                              "(a decimal integer without sign, space or leading zero)")
        timeout = int(text)
        if not LONG_TIMEOUT_MIN_S <= timeout <= LONG_TIMEOUT_MAX_S:
            raise HeaderError(f"L{lineno}: `timeout: {timeout}` is outside {LONG_TIMEOUT_MIN_S} to "
                              f"{LONG_TIMEOUT_MAX_S} seconds (a test that needs 300 s or less runs under "
                              "the driver's own limit and is not a long test)")

    twin_exempt = None
    if exempts:
        if len(exempts) != 1:
            raise HeaderError(f"L{exempts[1][0]}: more than one `twin-exempt:` line")
        lineno, twin_exempt = exempts[0]
        if suffix == ".vpr":
            raise HeaderError(f"L{lineno}: `twin-exempt:` does not apply to .vpr files")
        if not twin_exempt:
            raise HeaderError(f"L{lineno}: `twin-exempt:` needs a reason (why no test of "
                              "tests/annotations/negative/ derives from this one)")
        if twin is not None:
            raise HeaderError(f"L{lineno}: `twin-exempt:` and `twin:` contradict each other")
        if kind not in POSITIVE_KINDS:
            raise HeaderError(f"L{lineno}: `twin-exempt:` applies to positive tests only "
                              "(" + " or ".join(POSITIVE_KINDS) + ")")

    c_only = None
    if c_only_lines:
        lineno, c_only = c_only_lines[0]
        if len(c_only_lines) != 1:
            raise HeaderError(f"L{c_only_lines[1][0]}: more than one `c-only:` line")
        if suffix != ".c":
            raise HeaderError(f"L{lineno}: `c-only:` applies to .c files only")
        if not c_only:
            raise HeaderError(f"L{lineno}: `c-only:` needs a reason (why the test does not run "
                              "in c++20)")
        if "c++20" in modes:
            raise HeaderError(f"L{lineno}: `c-only:` contradicts `mode:` listing c++20")

    if suffix == ".vpr":
        if modes:
            raise HeaderError("`mode:` does not apply to .vpr files")
        if kind not in ("verified", "error"):
            raise HeaderError(f"`expect: {kind}` does not apply to .vpr files")
        if diags:
            raise HeaderError("`expect: frontend-warning` does not apply to .vpr files (Silicon "
                              "runs no front end)")
    else:
        for mode in modes:
            if mode not in MODE_OPTIONS:
                raise HeaderError(f"unknown mode `{mode}` (known: "
                                  + ", ".join(MODE_OPTIONS) + ")")
        if len(set(modes)) != len(modes):
            raise HeaderError("a mode is listed twice")
        modes = [] if kind == "frontend-refused" else (modes or DEFAULT_MODES[suffix])
    # a tie is for C++ alone: the driver refuses `--stdlib=` for a C program, and every tool that forwards `verify-options:`
    # forwards it to every mode
    for tie, item in ((STDLIB_OPTION, 2), (COMPILER_OPTION, 3)):
        if any(o.startswith(tie) for o in verify_options) and modes != ["c++20"]:
            raise HeaderError(f"L{verify_options_lines[0][0]}: `{tie}` ties a test to a C++ library: the test must run "
                              f"in c++20 only (the driver refuses the option for a C program, record 0083 item {item})")
    if len(platforms) > 1:
        raise HeaderError("more than one `platform:`")
    return Expectation(kind, errors, modes, diags, native_ok, twin, twin_exempt,
                       refused, fe_options, c_only, platforms[0] if platforms else None,
                       verify_options, timeout, internal_notes=notes)


def internal_note_problems(headers: dict) -> list[tuple[Path, str]]:
    """The tests whose `internal-note` lines and INTERNAL_NOTE_FILES disagree (decision 0088 item 2c)."""
    problems = []
    for f, exp in headers.items():
        if not isinstance(exp, Expectation):
            continue
        listed = rel(f) in INTERNAL_NOTE_FILES
        if exp.internal_notes and not listed:
            problems.append((f, "carries an `expect: internal-note` line and is not in INTERNAL_NOTE_FILES of "
                                "scripts/run_tests.py (decision 0088 item 2c: a note is listed only for an entry that a "
                                "record names)"))
        elif listed and not exp.internal_notes:
            problems.append((f, "is in INTERNAL_NOTE_FILES of scripts/run_tests.py and carries no `expect: internal-note` "
                                "line (decision 0088 item 2c)"))
    return problems


def _under(path: Path, directory: Path) -> bool:
    """Whether `path` is inside `directory` (relative to ROOT)."""
    try:
        path.resolve().relative_to((ROOT / directory).resolve())
    except ValueError:
        return False
    return True


def long_counterpart(directory: Path) -> Path | None:
    """The directory of the long-running tests of an area: tests/<area> is tests/long/<area> (decision 0057
    item 6: a long test follows the rules of its area).  None for a directory outside tests/ (the doc
    examples) and for tests/long itself."""
    parts = directory.parts
    if len(parts) >= 2 and parts[0] == "tests" and parts[1] != LONG_DIR.name:
        return LONG_DIR.joinpath(*parts[1:])
    return None


def under_area(path: Path, directory: Path) -> bool:
    """Whether `path` is inside `directory` or inside its long-running counterpart: every rule keyed on a
    directory of an area (native-ok, both modes, the negative directories, the twins) reads tests/long/<area>/
    like tests/<area>/, so that a long test cannot escape its area's rules by where it lives."""
    if _under(path, directory):
        return True
    counterpart = long_counterpart(directory)
    return counterpart is not None and _under(path, counterpart)


def is_long(path: Path) -> bool:
    """Whether `path` is under tests/long/: a long-running test is known by where it lives (the header
    must agree, see long_tier_problem), never by its header alone."""
    return _under(path, LONG_DIR)


def long_tier_problem(path: Path, exp: Expectation) -> str | None:
    """Decision 0057 item 2, the header is the tier: a `timeout:` line outside tests/long/ is an error, and
    so is a test under tests/long/ without one, or outside a directory of a known area (a long test must
    meet the rules of its area, which are keyed on the area's directory)."""
    if not is_long(path):
        if exp.timeout is not None:
            return (f"`timeout:` is only valid in a test under {LONG_DIR}/ (a long-running test, decision 0057); "
                    "a test elsewhere runs under the driver's 300 s")
        return None
    areas = [c for a, _ in TWIN_AREAS if (c := long_counterpart(a)) is not None]
    if not any(_under(path, a) for a in areas):
        return (f"a test under {LONG_DIR}/ lives in the directory of its area: "
                + ", ".join(f"{a}/" for a in areas) + " (its area's rules apply to it, decision 0057 item 6)")
    if exp.timeout is None:
        return (f"a test under {LONG_DIR}/ needs `// timeout: <seconds>` ({LONG_TIMEOUT_MIN_S} to "
                f"{LONG_TIMEOUT_MAX_S}) and is a `verified` or `error` .c or .cpp test (decision 0057)")
    return None


# `.c` tests under these directories run in both languages (c23 as C, c++20 as C++)
# unless they carry `// c-only: <reason>`.
DUAL_MODE_DIRS = (Path("tests/scalar"),
                  Path("tests/memory"),
                  Path("tests/vlibc"),
                  Path("doc/modules/ROOT/examples/verifying"),
                  Path("doc/modules/ROOT/examples/error-messages"),
                  Path("doc/modules/ROOT/examples/integer-semantics"),
                  Path("doc/modules/ROOT/examples/memory"),
                  # the tutorial and the developer guide (decision 0049)
                  Path("doc/modules/ROOT/examples/tutorial"),
                  Path("doc/modules/ROOT/examples/dev"))


def policy_problem(path: Path, text: str, exp: Expectation) -> str | None:
    """The native-ok policy: positive tests of the annotation layer, and every
    positive test that includes <cerastes.h>, must compile with ordinary
    compilers (`// expect: native-ok`); `.c` tests of DUAL_MODE_DIRS run in both
    modes or say why not.  None when `path` complies."""
    if path.suffix == ".c" and exp.c_only is None and exp.kind != "frontend-refused":
        for directory in DUAL_MODE_DIRS:
            if under_area(path, directory) and set(exp.modes) != {"c23", "c++20"}:
                return (f"a .c test under {directory}/ must run in both modes "
                        "(`// mode: c23, c++20`: the code is valid C and C++) or carry "
                        "`// c-only: <reason>`")
    if exp.kind == "frontend-ok" and path.suffix != ".vpr":
        # stock cpfe does not define __CERASTES__, so the annotations in such a
        # test are not even parsed: it would pass for nothing
        for directory in NATIVE_POLICY_DIRS:
            if under_area(path, directory):
                return (f"`expect: frontend-ok` is not allowed under {directory}/: stock cpfe "
                        "does not define __CERASTES__, so the annotations are not parsed "
                        "(use golden, frontend-error or frontend-warning)")
    if exp.kind not in POSITIVE_KINDS or exp.native_ok or path.suffix == ".vpr":
        return None
    if exp.kind == "verified" and exp.c_only is not None \
            and any(d.tag in NATIVE_REFUSED_WARNING_TAGS for d in exp.diags):
        # the ordinary compilers refuse the program under -Werror, so it cannot be native-ok
        return None
    for directory in NATIVE_POLICY_DIRS:
        if under_area(path, directory):
            return (f"a positive test under {directory}/ must carry "
                    "`// expect: native-ok` (it has to build with ordinary compilers)")
    if _CERASTES_H_RE.search(text):
        return ("a positive test that includes <cerastes.h> must carry "
                "`// expect: native-ok` (it has to build with ordinary compilers)")
    return None


def expects_failure(exp: Expectation) -> bool:
    """Whether the test expects at least one error (not only warnings)."""
    return (exp.kind in ("error", "rejected", "frontend-refused", "driver-refused")
            or (exp.kind == "frontend-diag" and any(d.severity == "error" for d in exp.diags)))


def twin_scan(area: Path, negative_dir: Path):
    """(positives, named) for an area: the positive tests that need a twin, with
    their modes, and {positive path: [(kind, modes, long) of the tests under negative_dir
    that name it]}, `long` saying that the twin is under tests/long/."""
    # the area's tests, and its long-running ones (decision 0057 item 6): a twin of either kind counts for both
    bases = [ROOT / area] + ([ROOT / c] if (c := long_counterpart(area)) is not None else [])
    positives: list[tuple[Path, list[str]]] = []
    named: dict[Path, list[tuple[str, list[str], bool]]] = {}
    for f in sorted(g for base in bases for g in base.rglob("*")):
        if f.suffix not in TEST_SUFFIXES or not f.is_file():
            continue
        try:
            exp = parse_header(f.read_text(), f.suffix)
        except HeaderError:
            continue  # reported by its own header check
        if under_area(f, negative_dir):
            if exp.twin:
                named.setdefault((ROOT / exp.twin).resolve(), []).append((exp.kind, exp.modes, is_long(f)))
        elif exp.kind in POSITIVE_KINDS and exp.twin_exempt is None:
            positives.append((f, exp.modes))
    return positives, named


def uncovered_modes(modes: list[str], twins: list[tuple]) -> list[str]:
    """The modes of a positive test in which no `error` twin runs: an error twin
    that runs in c23 only says nothing about the c++20 run of its positive."""
    return [m for m in modes if not any(t[0] == "error" and m in t[1] for t in twins)]


def counting_twins(positive: Path, twins: list[tuple]) -> list[tuple]:
    """The twins that count for `positive` (decision 0057 item 6, question 207): every one for a long test, and for any other
    test only those outside tests/long/.  CI never runs a long test, the PR tier never selects it and mutate.py never mutates
    it, so the must-fail half of invariant 2 for a test that CI runs cannot rest on one."""
    return list(twins) if is_long(positive) else [t for t in twins if not t[2]]


def cross_file_problems(areas: list[tuple[Path, Path]] | None = None
                        ) -> list[tuple[Path, str]]:
    """The twin rule in the other direction (invariant 2): every positive test
    under tests/annotations/ (and under tests/scalar/) is named by the `twin:`
    of a test under that area's negative/ directory, or says why not with
    `// twin-exempt: <reason>`; in ERROR_TWIN_AREAS one of those twins expects an
    `error` and, for each mode the positive runs in, one of them runs in that mode.
    Looks at the whole tree of each area, whatever was selected; `areas`
    (default: TWIN_AREAS) picks the areas to look at."""
    problems: list[tuple[Path, str]] = []
    for area, negative_dir in (TWIN_AREAS if areas is None else areas):
        counterpart = long_counterpart(area)
        if not (ROOT / area).is_dir() and not (counterpart is not None and (ROOT / counterpart).is_dir()):
            continue
        positives, named = twin_scan(area, negative_dir)
        need_error = area in ERROR_TWIN_AREAS
        for f, modes in positives:
            all_twins = named.get(f.resolve(), [])
            twins = counting_twins(f, all_twins)
            if need_error:
                missing = uncovered_modes(modes, twins)
                if not missing:
                    continue
                if not twins and all_twins:
                    why = (f"; its only twins are long-running tests under {LONG_DIR}/, which CI never runs: a positive test outside "
                           f"{LONG_DIR}/ needs an `error` twin outside it in each of its modes (decision 0057 item 6)")
                elif not twins:
                    why = ""
                elif not any(t[0] == "error" for t in twins):
                    why = "; it has only a `rejected` twin"
                else:
                    why = ("; no `error` twin runs in " + ", ".join(missing)
                           + " (a twin that runs in one mode says nothing about the other)")
                problems.append((f, f"a positive test under {area}/ must be the `twin:` of a test "
                                    f"under {negative_dir}/ that expects an `error` (a `rejected` "
                                    "twin does not count) (invariant 2), or carry "
                                    "`// twin-exempt: <reason>`" + why))
            elif not twins:
                problems.append((f, f"a positive test under {area}/ must be the `twin:` of a test "
                                    f"under {negative_dir}/ (invariant 2), or carry "
                                    "`// twin-exempt: <reason>`"))
    return problems


def count_error_twins(area: Path = Path("tests/scalar"),
                      negative_dir: Path = SCALAR_NEGATIVE_DIR) -> int:
    """The number of positive tests of `area` that have an `error` twin in each of
    their modes: the pairs of the acceptance count (a `rejected` twin is not one)."""
    positives, named = twin_scan(area, negative_dir)
    return sum(1 for f, modes in positives
               if not uncovered_modes(modes, counting_twins(f, named.get(f.resolve(), []))))


# What would neutralise the ordinary-compiler check from inside the file: a
# pragma that ignores or downgrades diagnostics (or marks the file a system
# header), and defining __CERASTES__ (`#undef` stays fine: it is what the
# header test of the off switch does).
_NEUTRALISE_RE = re.compile(
    r"^[ \t]*#[ \t]*(?:pragma[ \t]+(?:(?:clang|GCC)[ \t]+diagnostic[ \t]+(?:ignored|warning)\b"
    r"|(?:clang|GCC)[ \t]+system_header\b)|define[ \t]+__CERASTES__\b)", re.MULTILINE)


def native_neutralised(text: str) -> str | None:
    """The offending line of a native-ok test that switches its own check off."""
    m = _NEUTRALISE_RE.search(text)
    if not m:
        return None
    end = text.find("\n", m.end())
    return text[m.start():None if end < 0 else end].strip()


def twin_problem(path: Path, exp: Expectation) -> str | None:
    """The `twin:` rules: required under tests/annotations/negative/, and the
    twin must be an existing test outside it with a positive outcome."""
    negative = next((d for d in NEGATIVE_DIRS if under_area(path, d)), None)
    if negative is not None:
        if not expects_failure(exp):
            return (f"a test under {negative}/ must expect at least one error "
                    "(`frontend-error`, `error` or `rejected`); `golden`, `verified`, "
                    "`frontend-ok` and warning-only tests are not must-fail tests")
    if exp.twin is None:
        if negative is not None:
            return (f"a test under {negative}/ needs `// twin: <path>` naming the "
                    "positive test it was derived from")
        return None
    target = ROOT / exp.twin
    if not target.is_file():
        return f"`twin: {exp.twin}` does not exist (a dangling twin)"
    if target.resolve() == path.resolve():
        return "a test cannot be its own twin"
    if (inside := next((d for d in NEGATIVE_DIRS if under_area(target, d)), None)) is not None:
        return (f"`twin: {exp.twin}` is itself under {inside}/; a twin is the "
                "positive test, outside it")
    twin_exp = read_header(target)
    if isinstance(twin_exp, HeaderError):
        return f"`twin: {exp.twin}` has a bad header: {twin_exp}"
    if twin_exp.kind not in POSITIVE_KINDS:
        return (f"`twin: {exp.twin}` is not a positive test (its outcome is "
                f"`{twin_exp.kind}`; need " + " or ".join(POSITIVE_KINDS) + ")")
    return None


def read_header(path: Path) -> Expectation | HeaderError:
    """The expectation of a test file, or the error that makes its header bad."""
    try:
        text = path.read_text()
        exp = parse_header(text, path.suffix)
        neutralised = native_neutralised(text) if exp.native_ok else None
        if neutralised:
            raise HeaderError(f"a native-ok test cannot switch its own check off: "
                              f"`{neutralised}` (a diagnostic pragma or a definition of "
                              "__CERASTES__)")
        for problem in (long_tier_problem(path, exp), twin_problem(path, exp), policy_problem(path, text, exp)):
            if problem:
                raise HeaderError(problem)
        return exp
    except HeaderError as err:
        return err


# ---------------------------------------------------------------------------
# Silicon output
# ---------------------------------------------------------------------------

# Viper error kinds, from silver's viper/silver/verifier/VerificationError.scala
# at the pinned commit: (message prefix, Viper error id, harness category).
# Silicon's command line prints only the readable message, so the kind is
# recovered from the fixed text each error class starts with.
_VIPER_ERRORS = [
    (r"Assignment might fail\.", "assignment.failed", "assignment"),
    (r"Method call might fail\.", "call.failed", "call"),
    (r"Contract might not be well-formed\.", "not.wellformed", "wellformedness"),
    (r"The precondition of method \S+ might not hold\.", "call.precondition",
     "precondition"),
    (r"Precondition of function \S+ might not hold\.", "application.precondition",
     "precondition"),
    (r"Exhale might fail\.", "exhale.failed", "exhale"),
    (r"Inhale might fail\.", "inhale.failed", "inhale"),
    (r"Conditional statement might fail\.", "if.failed", "if"),
    (r"While statement might fail\.", "while.failed", "while"),
    (r"Assert might fail\.", "assert.failed", "assert"),
    # silver's termination plugin (TerminationErrors.scala), pinned by tests/viper-smoke/termination_kinds.vpr:
    # the function form has no name in the text; the method and loop forms are the ones decision 0013 maps
    (r"Function (?:\S+ )?might not terminate\.", "termination.failed", "termination"),
    (r"Method might not terminate\.", "termination.failed", "termination"),
    (r"Loop might not terminate\.", "termination.failed", "termination"),
    # silver's predicate-instance plugin (PredicateInstanceErrors.scala), pinned by
    # tests/viper-smoke/termination_instance_method.vpr and termination_instance_loop.vpr: the termination
    # plugin's read of the measured instance at a call or at a loop's head (record 0074 item 20)
    (r"Accessing predicate instance might fail\.", "predicateinstance.no.access", "termination"),
    (r"Postcondition of \S+ might not hold\.", "postcondition.violated",
     "postcondition"),
    (r"Folding .+? might fail\.", "fold.failed", "fold"),
    (r"Unfolding .+? might fail\.", "unfold.failed", "unfold"),
    (r"Packaging wand might fail\.", "package.failed", "package"),
    (r"Applying wand might fail\.", "apply.failed", "apply"),
    (r"Loop invariant .+? might not be preserved\.", "invariant.not.preserved",
     "invariant-preserved"),
    (r"Loop invariant .+? might not hold on entry\.", "invariant.not.established",
     "invariant-entry"),
    (r"Function might not be well-formed\.", "function.not.wellformed",
     "wellformedness"),
    (r"Predicate might not be well-formed\.", "predicate.not.wellformed",
     "wellformedness"),
    (r"Magic wand might not be well-formed\.", "wand.not.wellformed",
     "wellformedness"),
    (r"Referencing a wand might fail\.", "letwand.failed", "letwand"),
    (r"Quasihavoc might fail\.", "quasihavoc.failed", "quasihavoc"),
    (r"Quasihavocall might fail\.", "quasihavocall.failed", "quasihavoc"),
    (r"Applying heuristics failed\.", "heuristics.failed", "heuristics"),
    (r"An internal error occurred\.", "internal", "internal"),
]

# Viper error reasons: (Viper reason id, message pattern).
_VIPER_REASONS = [
    ("assertion.false", r"Assertion .+ might not hold\."),
    ("receiver.null", r"Receiver of .+ might be null\."),
    ("division.by.zero", r"Divisor .+ might be zero\."),
    ("negative.permission", r"Fraction .+ might be negative\."),
    ("permission.not.positive", r"Fraction .+ might not be positive\."),
    ("insufficient.permission", r"There might be insufficient permission to access .+"),
    ("invalid.perm.multiplication", r"Permission multiplication might not be possible.*"),
    ("wand.not.found", r"Magic wand instance not found\."),
    ("qp.not.injective", r"Quantified resource .+ might not be injective\."),
    ("quasihavocall.not.injective",
     r"Quasihavocall statement .+ might not be injective\."),
    ("labelled.state.not.reached", r"Did not reach labelled state .+"),
    ("seq.index.negative", r"Index .+ into .+ might be negative\."),
    ("seq.index.length", r"Index .+ into .+ might exceed sequence length\."),
    ("map.key.contains", r"Map .+ might not contain an entry at key .+"),
    ("epsilon.as.param", r"The parameter .+ might be an epsilon permission.*"),
    ("feature.unsupported", r".+ is not supported\..*"),
    ("unexpected.node", r".+ occurred unexpectedly\..*"),
    # termination (TerminationErrors.scala): the three messages of TupleSimpleFalse, TupleDecreasesFalse and
    # TupleBoundedFalse (sic: "might not bounded"), TupleConditionFalse, TerminationConditionFalse
    ("tuple.false", r"Termination measure might not (?:decrease or might not be bounded|decrease|bounded)\."),
    ("tuple.condition.false", r"Required tuple condition might not hold\."),
    ("termination.condition.false", r"Required termination condition might not hold\."),
]

VIPER_CATEGORIES = {category for _, _, category in _VIPER_ERRORS}
VIPER_REASONS = {reason for reason, _ in _VIPER_REASONS}

# Never an acceptable outcome, whatever the expectation says.
UNKNOWN = "unknown"
TIMEOUT = "timeout"

_ERROR_KINDS = [(re.compile(text + r"\s+(?P<rest>.*)", re.DOTALL), viper_id, category)
                for text, viper_id, category in _VIPER_ERRORS]
_REASON_KINDS = [(reason, re.compile(pattern, re.DOTALL))
                 for reason, pattern in _VIPER_REASONS]
_TIMED_OUT_RE = re.compile(r"\s*An SMT query timed out after \d+ms\.$")
_POSITION_RE = re.compile(
    r"\s*\((?P<file>[^()@]+)@(?P<line>\d+)\.(?P<col>\d+)"
    r"(?:--(?P<eline>\d+)\.(?P<ecol>\d+))?\)\s*$")
_ENTRY_RE = re.compile(r"^\s*\[\s*(\d+)\] (.*)$")


@dataclasses.dataclass(frozen=True)
class ReportedError:
    category: str
    reason: str
    line: int
    file: str
    message: str

    def __str__(self) -> str:
        reason = f":{self.reason}" if self.reason else ""
        return f"{self.category}{reason} @ L{self.line}: {self.message}"


@dataclasses.dataclass
class SiliconResult:
    verified: bool
    errors: list[ReportedError]
    problem: str | None  # set when the output is not a clean verdict
    warnings: list[str] = dataclasses.field(default_factory=list)  # the accepted axiomatisation warnings, in order


def classify(message: str) -> tuple[str, str, str | None, int | None]:
    """Split one Silicon error message into (category, reason, file, line).

    Messages that are not Viper verification errors (parse and type errors,
    crashes) get category `unknown`; solver timeouts get reason `timeout`.
    """
    file = line = None
    if m := _POSITION_RE.search(message):
        file, line = m.group("file"), int(m.group("line"))
        message = message[:m.start()]
    message = message.strip()
    for regex, _viper_id, category in _ERROR_KINDS:
        if m := regex.fullmatch(message):
            rest = m.group("rest")
            if _TIMED_OUT_RE.search(rest):
                return category, TIMEOUT, file, line
            for reason, reason_re in _REASON_KINDS:
                if reason_re.fullmatch(rest):
                    return category, reason, file, line
            return category, UNKNOWN, file, line
    return UNKNOWN, UNKNOWN, file, line


_BANNER_RE = re.compile(r"^Silicon \S+( \(.*\))?\s*$")
_SUCCESS_LINE_RE = re.compile(r"^Silicon finished verification successfully\b.*$")
_FOUND_LINE_RE = re.compile(r"^Silicon found (\d+) errors? in .*:\s*$")
# Decision 0062 item 11, "One accepted warning" (owner, question 275): Silicon prints, before its verdict, that it could not resolve an
# expression during the axiomatisation of a function, when a read or an application of a `pure` function stands on a branch no path of the
# function's `requires` reaches.  Exactly this line, for a `pf_<name>__<id>` function, is no stray line whatever the verdict (the driver,
# src/driver/silicon_output.cpp, accepts the same line); any other warning, and this one for another function or in another text, is not.
_AXIOMATISATION_WARNING_RE = re.compile(
    r"^Could not resolve expression .+ \([^)]*@\d+\.\d+(--\d+\.\d+)?\) during the axiomatisation of function "
    r"(?P<function>pf_[A-Za-z_][A-Za-z0-9_]*__[0-9]+)\. "
    r"This typically happens if the expression is on an infeasible path, i\.e\. is dead code\. "
    r"The unresolved expression will be replaced by a fresh symbol, i\.e\. an arbitrary value\.$")


def parse_silicon_output(output: str, returncode: int) -> SiliconResult:
    """Silicon's output as a verdict.  The output is accepted only if it is the banner, exactly one verdict
    line and its error list, nothing else: a warning, a stack trace or a second verdict means that something
    else happened and is "no verdict" (decision 0011 item 11; src/driver/silicon_output.cpp reads it the
    same way, and the self-test requires the two to agree).  The one exception is decision 0062 item 11's
    axiomatisation warning of a `pf_<name>__<id>` function, before the verdict (`_AXIOMATISATION_WARNING_RE`)."""
    entries: list[str] = []
    warnings: list[str] = []
    stray = ""  # the first line that is neither part of a verdict nor of an error message
    banners = successes = founds = 0
    found_count = ""
    for raw in output.splitlines():
        if m := _ENTRY_RE.match(raw):
            entries.append(m.group(2))
        elif not raw.strip():
            continue
        elif successes + founds == 0 and _AXIOMATISATION_WARNING_RE.match(raw):
            warnings.append(raw)  # before the verdict only: Silicon prints it while it axiomatises, never after
        elif _SUCCESS_LINE_RE.match(raw):
            successes += 1
        elif m := _FOUND_LINE_RE.match(raw):
            founds += 1
            found_count = m.group(1)
        elif _BANNER_RE.match(raw):
            banners += 1
        elif entries:
            entries[-1] += "\n" + raw.strip()  # the rest of a multi-line message
        elif not stray:
            stray = raw

    errors = []
    for entry in entries:
        category, reason, file, line = classify(entry)
        errors.append(ReportedError(category, reason, line or 0, file or "?",
                                    " ".join(entry.split())))

    no_verdict = f"Silicon did not produce a verdict (exit status {returncode})"
    if successes + founds == 0:
        return SiliconResult(False, errors, no_verdict, warnings)
    if stray or banners != 1 or successes + founds != 1:
        unexpected = f" (unexpected line: {stray[:120]})" if stray else ""
        return SiliconResult(False, errors, "Silicon's output is not a banner and one verdict"
                             f"{unexpected} (exit status {returncode})", warnings)
    if successes == 1 and not entries and returncode == 0:
        return SiliconResult(True, [], None, warnings)
    problem = None
    if founds != 1 or returncode != 1:
        problem = no_verdict
    elif int(found_count) != len(errors):
        problem = f"Silicon reported {found_count} errors but {len(errors)} were parsed"
    return SiliconResult(False, errors, problem, warnings)


def same_file(a: str | None, b: str | None) -> bool:
    """Two diagnostic file names name the same file.

    Equal normalised strings do (a relative path the front end printed for a user header is
    compared as it always was).  A relative name against an absolute one is the third case: the
    front end prints a header it found through an absolute `--sys_include` directory (vlibc's
    `<string.h>`) with its absolute path, while an `expect:` line names it by its path from the
    repository root.  The relative name is resolved against ROOT, and the two match only when both
    name the same real path; a different file with the same tail does not match."""
    if a is None or b is None:
        return False
    if os.path.normpath(a) == os.path.normpath(b):
        return True
    if os.path.isabs(a) == os.path.isabs(b):
        return False
    relative, absolute = (b, a) if os.path.isabs(a) else (a, b)
    return os.path.realpath(ROOT / relative) == os.path.realpath(absolute)


def compare_errors(expected: list[ExpectedError], reported: list[ReportedError],
                   test_file: str) -> list[str]:
    """Return mismatch descriptions; empty when the outcome is exactly right.

    An expected error is in the test file unless it names a header
    (`@ <file>:L<n>`); an error in any other file is a failure."""
    problems = []
    remaining = list(reported)
    allowed = {test_file} | {e.file for e in expected if e.file}
    for r in reported:
        if not any(same_file(r.file, f) for f in allowed):
            problems.append(f"error reported in another file ({r.file}): {r}")
            remaining.remove(r)
        elif r.category == UNKNOWN or r.reason in (UNKNOWN, TIMEOUT):
            what = "solver timeout" if r.reason == TIMEOUT else "unrecognized error"
            problems.append(f"{what}: {r.message}")
            remaining.remove(r)

    def where(e: ExpectedError) -> str:
        return e.file or test_file

    def matches(e: ExpectedError, r: ReportedError) -> bool:
        return (e.category == r.category and e.line == r.line and same_file(r.file, where(e))
                and (e.reason is None or e.reason == r.reason))

    unmatched = []
    for e in expected:
        hit = next((r for r in remaining if matches(e, r)), None)
        if hit is None:
            unmatched.append(e)
        else:
            remaining.remove(hit)

    # Pair leftovers to say *how* an expected error was missed.
    for e in unmatched:
        in_file = [r for r in remaining if same_file(r.file, where(e))]
        same_kind = next((r for r in in_file if r.category == e.category
                          and (e.reason is None or e.reason == r.reason)), None)
        same_line = next((r for r in in_file if r.line == e.line), None)
        if same_kind is not None:
            problems.append(f"wrong line: expected {e}, got {same_kind}")
            remaining.remove(same_kind)
        elif same_line is not None:
            problems.append(f"wrong reason: expected {e}, got {same_line}")
            remaining.remove(same_line)
        else:
            problems.append(f"missing error: expected {e}")
    for r in remaining:
        problems.append(f"unexpected error: {r}")
    return problems


# ---------------------------------------------------------------------------
# The C++ libraries (record 0083 items 2 and 9)
# ---------------------------------------------------------------------------

def compiler_fixture(exp: Expectation) -> str | None:
    """The name of the stand-in compiler that a test's `--compiler=` gives the driver, or None."""
    return next((Path(o[len(COMPILER_OPTION):]).name for o in exp.verify_options if o.startswith(COMPILER_OPTION)), None)


def tied_library(exp: Expectation) -> str | None:
    """The library a test is tied to by its `--stdlib=`, else by what its `--compiler=` fixture answers, or None."""
    named = next((o[len(STDLIB_OPTION):] for o in exp.verify_options if o.startswith(STDLIB_OPTION)), None)
    if named is not None:
        return named
    fixture = compiler_fixture(exp)
    return None if fixture is None else COMPILER_FIXTURE_LIBRARIES[fixture]


def tie_name(exp: Expectation) -> str:
    """How a skip line names what ties a test to its library."""
    library = tied_library(exp)
    fixture = compiler_fixture(exp)
    if fixture is None or f"{STDLIB_OPTION}{library}" in exp.verify_options:
        return f"{STDLIB_OPTION}{library}"
    return f"{COMPILER_OPTION}{fixture}, which answers {library}"


def installed_libraries(env: dict[str, str]) -> list[str]:
    """The `--stdlib=` values of the host's table (build/env.sh), the default first; empty when it has none."""
    return env.get(STDLIB_TABLE_VARIABLE, "").split()


def library_variable(library: str, what: str) -> str:
    """The variable of build/env.sh that holds `what` of the row `library` (bootstrap.sh section 6a): `MAJOR`, the major
    version; `GCC_INSTALL_DIR`, the GCC installation of a libstdc++ row."""
    return "CERASTES_CXX_LIBRARY_" + library.upper().replace("+", "X").replace("-", "_") + "_" + what


def default_family(env: dict[str, str]) -> str | None:
    """`libc++` or `libstdc++`: what a run without `--stdlib=` reads; None when the environment holds no table."""
    rows = installed_libraries(env)
    return rows[0].partition("-")[0] if rows else None


def unavailable_library(exp: Expectation, env: dict[str, str]) -> str | None:
    """The library the test is tied to when the host's table has no such row, else None: the test cannot run here."""
    library = tied_library(exp)
    return None if library is None or library in installed_libraries(env) else library


def library_skip_reason(library: str, env: dict[str, str], tie: str | None = None) -> str:
    """Why a test tied to `library` is not run here: the words every tool that skips it says after the test's name."""
    return (f"tied to {tie or STDLIB_OPTION + library}, which is not installed here ({' '.join(installed_libraries(env))}) "
            "(record 0083 item 9)")


def stdlib_args(mode: str, library: str | None) -> list[str]:
    """What the second pass adds to a command: `--stdlib=` on a C++ run, nothing on a C one or outside the pass."""
    return [STDLIB_OPTION + library] if library is not None and mode == "c++20" else []


_ANGLE_INCLUDE_RE = re.compile(r"^[ \t]*#[ \t]*include[ \t]*<([^>\n]*)>", re.MULTILINE)


def includes_cxx_library(path: Path) -> bool:
    """Whether the file's own text has an `#include <name>` whose name does not end in `.h` (comments and `#if 0` aside):
    what the second pass selects by (record 0083 item 9)."""
    try:
        text = path.read_bytes().decode("utf-8", "replace")
    except OSError:
        return False
    return any(not name.strip().endswith(".h") for name in _ANGLE_INCLUDE_RE.findall(active_source_text(text)))


def in_second_pass(path: Path, exp: Expectation) -> bool:
    """Whether the second pass runs the test: a C++ run, of a test that includes a C++ library header, not tied to one."""
    return "c++20" in exp.modes and tied_library(exp) is None and includes_cxx_library(path)


def second_pass_selects(path: Path) -> bool:
    """in_second_pass of a test file, by its own header (scripts/check_parts.py's part `libcxx`)."""
    exp = read_header(path)
    return isinstance(exp, Expectation) and in_second_pass(path, exp)


# ---------------------------------------------------------------------------
# Golden files
# ---------------------------------------------------------------------------

def golden_path(test: Path, mode: str, modes: list[str]) -> Path:
    """The golden file of `test` in `mode`, given all the test's modes."""
    suffix = GOLDEN_SUFFIX if len(modes) == 1 else f".{mode}{GOLDEN_SUFFIX}"
    return test.with_name(test.name + suffix)


def library_golden_path(test: Path, mode: str, modes: list[str], family: str) -> Path:
    """The golden file of the C++ run of `test` for one library: `<name>.<family>.golden` for `<name>.golden`."""
    shared = golden_path(test, mode, modes)
    return shared.with_name(shared.name[:-len(GOLDEN_SUFFIX)] + f".{family}{GOLDEN_SUFFIX}")


def golden_read_path(test: Path, mode: str, modes: list[str], family: str | None) -> Path:
    """The golden file a run compares with (record 0083 item 9): for a C++ run under the library `family`, the file of that
    library if it exists, else the shared one; where neither exists and the other library has a file, the missing one is
    this library's.  A C run, and a run whose library is unknown, reads the shared file."""
    shared = golden_path(test, mode, modes)
    if mode != "c++20" or family is None:
        return shared
    own = library_golden_path(test, mode, modes, family)
    if own.is_file() or (not shared.is_file() and any(library_golden_path(test, mode, modes, f).is_file()
                                                      for f in LIBRARY_FAMILIES)):
        return own
    return shared


def golden_write_path(test: Path, mode: str, modes: list[str], family: str | None, second_pass: bool,
                      actual: str) -> Path:
    """The golden file `--update-golden` writes: the file of the library that ran.  A test without per-library files keeps
    its `<test>.golden`, except that the second pass never overwrites it (it is what the default library prints): where
    the pass prints something else, or finds no file at all, it writes its own library's file."""
    shared = golden_path(test, mode, modes)
    read = golden_read_path(test, mode, modes, family)
    if read != shared or mode != "c++20" or family is None or not second_pass:
        return read
    if shared.is_file() and read_exact(shared) == actual:
        return shared
    return library_golden_path(test, mode, modes, family)


def golden_text(stdout: str, stderr: str) -> str:
    """The text a golden file holds for one front-end run.

    stdout as is; if stderr is not empty, a `--- stderr ---` line and stderr.
    A missing final newline on stdout is made explicit rather than added, so
    that it still shows up as a difference.
    """
    text = stdout
    if stderr:
        if text and not text.endswith("\n"):
            text += "\n" + NO_NEWLINE_MARKER + "\n"
        text += STDERR_MARKER + "\n" + stderr
    return text


def _split_lines(text: str) -> list[str]:
    """Split on "\\n" only, keeping the line ends (so "\\r" stays visible)."""
    parts = text.split("\n")
    lines = [p + "\n" for p in parts[:-1]]
    if parts[-1]:
        lines.append(parts[-1])
    return lines


_TRAILING_WS_RE = re.compile(r"[ \t\r\f\v]+$")
_WS_NAMES = {" ": "<SP>", "\t": "<TAB>", "\r": "<CR>", "\f": "<FF>", "\v": "<VT>"}


def _show(line: str) -> str:
    """A diff line, printable, with whitespace at its end made visible."""
    if m := _TRAILING_WS_RE.search(line):
        line = line[:m.start()] + "".join(_WS_NAMES[c] for c in m.group())
    return printable(line)


def printable(text: str) -> str:
    """`text` with undecodable bytes (surrogate escapes) shown as escapes."""
    return text.encode("utf-8", "backslashreplace").decode("utf-8")


def compare_golden(expected: str, actual: str, golden_name: str = "golden") -> list[str]:
    """Return mismatch descriptions; empty when `actual` is exactly `expected`.

    The first entry says what differs; the others are a unified diff from the
    golden file (-) to the actual output (+).
    """
    if expected == actual:
        return []

    def normalized(text: str) -> list[str]:
        return [line.rstrip() for line in text.rstrip().split("\n")]

    summary = f"output differs from {golden_name} (- golden, + actual)"
    if normalized(expected) == normalized(actual):
        summary += "; only in whitespace at line ends or at the end of the file"
    problems = [summary + ":"]
    for line in difflib.unified_diff(_split_lines(expected), _split_lines(actual),
                                     f"{golden_name} (golden)", "actual output"):
        if line.endswith("\n"):
            problems.append(_show(line[:-1]))
        else:
            problems.append(_show(line))
            problems.append("\\ No newline at end of file")
    return problems


@dataclasses.dataclass
class ToolRun:
    """The result of running a tool once."""
    returncode: int | None  # None: it did not run to completion (see error)
    stdout: str = ""
    stderr: str = ""
    error: str | None = None  # why it did not run to completion


def run_problems(run: ToolRun) -> list[str]:
    """Problems with a front-end run itself: it did not finish, it failed, or
    it printed nothing (an empty golden test would pass vacuously)."""
    if run.returncode is None:
        return [f"cerastes-fe {run.error}"]
    problems = []
    if run.returncode < 0:
        problems.append(f"cerastes-fe crashed (signal {-run.returncode})")
    elif run.returncode != 0:
        problems.append(f"cerastes-fe exited with status {run.returncode}")
    if not golden_text(run.stdout, run.stderr):
        problems.append("cerastes-fe printed nothing; an empty golden test would "
                        "pass vacuously")
    if not walk_finished(run.stdout):
        problems.append("walker did not finish: stdout does not end with an "
                        "`end walk: <R> routines reported, <U> routines with bodies "
                        "in non-system files outside the primary file` line")
    return problems


def walk_finished(stdout: str) -> bool:
    """Whether the last line of stdout is the walker's `end walk:` line."""
    lines = stdout.split("\n")
    return (len(lines) >= 2 and lines[-1] == ""
            and END_WALK_RE.fullmatch(lines[-2]) is not None)


def evaluate_golden(run: ToolRun, expected: str | None, golden_name: str) -> list[str]:
    """Problems with one golden-test run; empty when it passes.

    `expected` is the golden file's text, or None if the file is missing.  A
    failed run fails even if its output matches the golden file.
    """
    problems = run_problems(run)
    if run.returncode is None:
        return problems
    if expected is None:
        problems.append(f"missing golden file {golden_name}; review the output "
                        "(-v) and create it with --update-golden")
    else:
        problems += compare_golden(expected, golden_text(run.stdout, run.stderr),
                                   golden_name)
    return problems


def read_exact(path: Path) -> str:
    """A file's text, byte for byte (no newline translation, any bytes)."""
    return path.read_bytes().decode("utf-8", "surrogateescape")


def write_exact(path: Path, text: str) -> None:
    path.write_bytes(text.encode("utf-8", "surrogateescape"))


def find_orphan_goldens(goldens: list[Path],
                        headers: dict[Path, Expectation | HeaderError]) -> list[Path]:
    """The golden files that no golden test among `headers` uses.

    Goldens next to a test whose header is bad are not called orphans: the
    header error is reported instead.
    """
    claimed: set[Path] = set()
    for test, exp in headers.items():
        if isinstance(exp, Expectation):
            if exp.kind == "golden":
                modes = exp.all_modes or exp.modes
                for m in modes:
                    own = [library_golden_path(test, m, modes, f) for f in LIBRARY_FAMILIES] if m == "c++20" else []
                    claimed |= {g.resolve() for g in own}
                    # a test with a file for each library never reads `<test>.golden`
                    if not (own and all(g.is_file() for g in own)):
                        claimed.add(golden_path(test, m, modes).resolve())
        else:
            parent = test.parent.resolve()
            claimed |= {g.resolve() for g in goldens
                        if g.parent.resolve() == parent
                        and g.name.startswith(test.name + ".")}
    return [g for g in goldens if g.resolve() not in claimed]


ORPHAN_MESSAGE = ("orphan golden file: no golden test uses it (a renamed or "
                  "removed test, a changed mode list or expectation?); delete it "
                  "or restore its test")


# ---------------------------------------------------------------------------
# Front-end diagnostics (`frontend-error` / `frontend-warning`)
# ---------------------------------------------------------------------------

# The options of a diagnostics test, after the mode option.  Never
# --no_code_gen: the cerastes back end has to run, or its diagnostics (future
# `#cerastes-<tag>` ones) could never appear.
DIAG_OPTIONS = ["--brief_diagnostics", "--display_error_number", "--no_colors"]
# Where the back end's diagnostics are declared once there are any (ROOT
# relative).  Until the file exists, a `cerastes-` tag is a header error.
CERASTES_DIAGNOSTICS_DEF = Path("src/backend/diagnostics.def")
# EDG's exit status for a compilation with errors; with only warnings it is 0.
EDG_ERRORS_STATUS = 2
# A refusal of the cerastes driver (src/driver/main.cpp), before EDG runs: this
# prefix, one line on stderr, exit status 2.  EDG's own command-line error is the
# other accepted shape: three lines and exit status 4 (REFUSED_EDG_LINES).
REFUSAL_PREFIX = "cerastes-fe: error: "
REFUSAL_STATUS = 2
# `Command-line error #N: message` with --display_error_number, else `Command-line error: message`
EDG_CMDLINE_RE = re.compile(r"^Command-line error(?: #\d+)?: \S")
EDG_CMDLINE_STATUS = 4
EDG_CMDLINE_TRAILER = ("1 catastrophic error detected in this compilation.",
                       "Compilation terminated.")

_CODES_RE = re.compile(r"^\s*(ec_\w+) /\* = (\d+) \*/", re.MULTILINE)
_TAGS_START_RE = re.compile(r"error_tags\[NUMBER_OF_ERROR_TAGS\]")
_TAG_ENTRY_RE = re.compile(r'^\s*\{ "([^"]+)", (ec_\w+) \}', re.MULTILINE)
_TAG_COUNT_RE = re.compile(r"^#define NUMBER_OF_ERROR_TAGS (\d+)", re.MULTILINE)


@dataclasses.dataclass
class TagRegistry:
    """EDG's diagnostic tags and numbers, read from the generated headers.

    err_data.h has the tag table `{ "tag", ec_name }` (NUMBER_OF_ERROR_TAGS
    entries), err_codes.h the number of each `ec_name /* = N */`.  The headers
    are generated from the EDG tree's own error_msg.txt, so they must come from
    the stock build of the *active* tree ($CERASTES_EDG_GEN, decision 0005).
    """
    numbers: dict[str, int]  # tag -> number
    tags: dict[int, str]  # number -> tag

    @classmethod
    def parse(cls, codes_text: str, data_text: str) -> "TagRegistry":
        codes = {name: int(n) for name, n in _CODES_RE.findall(codes_text)}
        if not codes:
            raise UsageError("err_codes.h has no `ec_name /* = N */` entries")
        start = _TAGS_START_RE.search(data_text)
        count = _TAG_COUNT_RE.search(data_text)
        if not start or not count:
            raise UsageError("err_data.h has no error_tags table (the generated "
                             "header's format changed?)")
        entries = _TAG_ENTRY_RE.findall(data_text, start.end())
        if len(entries) != int(count.group(1)):
            raise UsageError(f"err_data.h declares {count.group(1)} error tags but "
                             f"{len(entries)} were parsed (the format changed?)")
        numbers: dict[str, int] = {}
        for tag, name in entries:
            if name not in codes:
                raise UsageError(f"err_data.h tag `{tag}` names {name}, which "
                                 "err_codes.h does not define")
            if tag in numbers:
                raise UsageError(f"err_data.h lists the tag `{tag}` twice")
            numbers[tag] = codes[name]
        return cls(numbers, {n: t for t, n in numbers.items()})

    @classmethod
    def load(cls, gen_dir: str | Path) -> "TagRegistry":
        gen = Path(gen_dir)
        try:
            return cls.parse(read_exact(gen / "err_codes.h"), read_exact(gen / "err_data.h"))
        except OSError as err:
            raise UsageError(f"cannot read EDG's generated headers in {gen} ({err}); "
                             "run scripts/bootstrap.sh") from err


_registry_cache: dict[tuple[str, int, int], TagRegistry] = {}


def load_registry(env: dict[str, str]) -> TagRegistry:
    """The tag registry of the active EDG build (`CERASTES_EDG_GEN`)."""
    gen = env.get("CERASTES_EDG_GEN")
    if not gen:
        raise UsageError("CERASTES_EDG_GEN not set; run scripts/bootstrap.sh first")
    try:
        key = (gen, (Path(gen) / "err_data.h").stat().st_mtime_ns,
               (Path(gen) / "err_codes.h").stat().st_mtime_ns)
    except OSError:
        return TagRegistry.load(gen)  # raises the usage error
    if key not in _registry_cache:
        _registry_cache[key] = TagRegistry.load(gen)
    return _registry_cache[key]


def load_cerastes_tags(path: Path | None = None) -> set[str] | None:
    """The back end's diagnostic tags, from src/backend/diagnostics.def (lines
    `MACRO(tag, ...)`, the tag a bare or quoted lower-case word); None when the
    file does not exist yet."""
    path = ROOT / CERASTES_DIAGNOSTICS_DEF if path is None else path
    if not path.is_file():
        return None
    return set(re.findall(r'^[ \t]*[A-Z][A-Z0-9_]*\([ \t]*"?([a-z][a-z0-9_-]*)"?[ \t]*[,)]',
                          read_exact(path), re.MULTILINE))


def validate_diag_tags(exp: Expectation, registry: TagRegistry,
                       cerastes_tags: set[str] | None) -> HeaderError | None:
    """The header error for the first unknown diagnostic tag of `exp`, or None."""
    for d in exp.diags:
        if d.tag.startswith(CERASTES_TAG_PREFIX):
            if cerastes_tags is None:
                return HeaderError(
                    f"unknown diagnostic `{d.tag}`: no cerastes diagnostics are defined "
                    f"yet ({CERASTES_DIAGNOSTICS_DEF} does not exist)")
            if d.tag[len(CERASTES_TAG_PREFIX):] not in cerastes_tags:
                return HeaderError(f"unknown cerastes diagnostic `{d.tag}` (not in "
                                   f"{CERASTES_DIAGNOSTICS_DEF})")
        elif d.tag not in registry.numbers:
            close = difflib.get_close_matches(d.tag, registry.numbers, n=3)
            hint = f"; did you mean {', '.join(close)}?" if close else ""
            return HeaderError(f"unknown EDG diagnostic tag `{d.tag}` (not in "
                               f"err_data.h){hint}")
    return None


def check_diag_headers(headers: dict[Path, "Expectation | HeaderError"],
                       env: dict[str, str]) -> None:
    """Replace, in `headers`, the expectations with an unknown diagnostic tag by
    the header error.  Needs the generated headers only if a test has diags."""
    needing = [f for f, e in headers.items() if isinstance(e, Expectation) and e.diags]
    if not needing:
        return
    registry = load_registry(env)
    cerastes_tags = load_cerastes_tags()
    for f in needing:
        err = validate_diag_tags(headers[f], registry, cerastes_tags)  # type: ignore[arg-type]
        if err is not None:
            headers[f] = err


# A primary diagnostic line starts in column 0:
#   "file", line N (col. C): error #NNNN[-D]: message
#   Command-line error #NNN: message       (no position)
# Back-end diagnostics (future) print `#cerastes-<tag>` in the id position.
_FE_DIAG_RE = re.compile(
    r'^(?:"(?P<file>.+?)", line (?P<line>\d+)(?: \(col\. (?P<col>\d+)\))?: )?'
    r'(?P<severity>(?i:catastrophic error|command-line error|internal error|error|'
    r'warning|remark|note)) '
    r'#(?P<id>\d+|cerastes-[a-z0-9_]+(?:-[a-z0-9_]+)*)(?P<disc>-D)?: (?P<message>.*)$')
_FE_SUMMARY_RE = re.compile(
    r'^(?:(?P<errors>\d+) errors?(?: and (?P<cat_too>\d+) catastrophic errors?)?'
    r'|(?P<cats>\d+) catastrophic errors?) detected in '
    r'(?:the compilation of ".*"|this compilation)\.$')
_FE_TERMINATORS = {
    "Compilation terminated.": "the front end terminated (catastrophic or command-line error)",
    "Compilation aborted.": "the front end aborted (internal error)",
    "Error limit reached.": "the front end stopped at its error limit; the list is incomplete",
}
# Severities (lower case) that fail a test whatever it expects.
_FE_FATAL = ("catastrophic error", "command-line error", "internal error")


@dataclasses.dataclass
class FeDiag:
    severity: str  # error, warning, remark, note, catastrophic error, ...
    id: str  # "NNNN" or "cerastes-<tag>"
    file: str | None
    line: int | None
    col: int | None
    message: str
    discretionary: bool = False

    def tag(self, registry: TagRegistry) -> str:
        """The tag this diagnostic is expected under (`#NNNN` if it has none)."""
        if self.id.startswith(CERASTES_TAG_PREFIX):
            return self.id
        return registry.tags.get(int(self.id), f"#{self.id}")

    def where(self) -> str:
        if self.line is None:
            return "(no position)"
        col = f":{self.col}" if self.col is not None else ""
        return f"L{self.line}{col}"


@dataclasses.dataclass
class FeParse:
    diags: list[FeDiag]  # primary diagnostics, in order (notes and remarks included)
    problems: list[str]  # output that cannot be classified, terminations, ...
    summary_errors: int | None  # the `N errors detected` count, if printed


def parse_fe_diagnostics(stderr: str) -> FeParse:
    """Parse the diagnostics of a front-end run made with DIAG_OPTIONS.

    Primary lines start in column 0; indented lines and blank lines continue the
    previous diagnostic (argument lists, instantiation contexts) and are
    dropped.  Any other column-0 line that is neither the sign-off summary nor
    a termination notice is a problem (`unrecognized front-end output`), so a
    format this parser does not know can never pass silently.
    """
    diags: list[FeDiag] = []
    problems: list[str] = []
    summary: int | None = None
    for raw in stderr.split("\n"):
        if not raw.strip() or raw[0] in " \t":
            continue
        if m := _FE_DIAG_RE.match(raw):
            diags.append(FeDiag(m.group("severity").lower(), m.group("id"), m.group("file"),
                                int(m.group("line")) if m.group("line") else None,
                                int(m.group("col")) if m.group("col") else None,
                                m.group("message"), bool(m.group("disc"))))
        elif m := _FE_SUMMARY_RE.match(raw):
            if summary is not None:
                problems.append(f"unrecognized front-end output: a second summary line: {raw}")
            summary = int(m.group("errors") or 0)
        elif raw in _FE_TERMINATORS:
            problems.append(_FE_TERMINATORS[raw])
        else:
            problems.append(f"unrecognized front-end output: {raw}")
    return FeParse(diags, problems, summary)


def _describe(d: FeDiag, registry: TagRegistry, filename: str | None = None) -> str:
    """`tag @ L<line>:<col>: message`, with the file if it is not `filename`."""
    if d.file is None:
        return f"{d.tag(registry)}: {d.message}"
    where = d.where() if d.file == filename else f"{d.where()} in {d.file}"
    return f"{d.tag(registry)} @ {where}: {d.message}"


def compare_diags(expected: list[ExpectedDiag], diags: list[FeDiag], registry: TagRegistry,
                  filename: str) -> list[str]:
    """Mismatch descriptions between the expected diagnostics and the ones the
    front end printed, errors and warnings separately; empty when exact.
    Notes and remarks never count.  A diagnostic is in the test file unless the
    expectation names a header (`rejected` tests); one in any other file is
    unexpected, whatever it is."""
    problems = []
    allowed = {filename} | {e.file for e in expected if e.file}
    for severity in ("error", "warning"):
        remaining = [d for d in diags if d.severity == severity]
        for d in list(remaining):
            if d.file is None and any(e.positionless and e.severity == severity for e in expected):
                continue  # judged below: a `@ none` line may name it, and what it does not name is unexpected
            if not any(same_file(d.file, f) for f in allowed):
                problems.append(f"unexpected {severity} (in {d.file or 'no file'}): "
                                f"{_describe(d, registry, d.file)}")
                remaining.remove(d)
        unmatched = []
        for e in (x for x in expected if x.severity == severity):
            hit = next((d for d in remaining
                        if d.tag(registry) == e.tag
                        and ((d.file is None and d.line is None) if e.positionless
                             else (d.line == e.line and same_file(d.file, e.file or filename)))), None)
            if hit is None:
                unmatched.append(e)
            else:
                remaining.remove(hit)
        for e in unmatched:
            if e.positionless:
                problems.append(f"missing {severity}: expected {e} (an error with no position)")
                continue
            in_file = [d for d in remaining if same_file(d.file, e.file or filename)]
            same_tag = next((d for d in in_file if d.tag(registry) == e.tag), None)
            same_line = next((d for d in in_file if d.line == e.line), None)
            if same_tag is not None:
                problems.append(f"wrong line: expected {severity} {e}, got "
                                f"{_describe(same_tag, registry, e.file or filename)}")
                remaining.remove(same_tag)
            elif same_line is not None:
                problems.append(f"wrong diagnostic at this line: expected {severity} {e}, "
                                f"got {_describe(same_line, registry, e.file or filename)}")
                remaining.remove(same_line)
            else:
                problems.append(f"missing {severity}: expected {e}")
        for d in remaining:
            problems.append(f"unexpected {severity}: {_describe(d, registry, filename)}")
    return problems


def evaluate_refused(run: ToolRun, exp: Expectation) -> list[str]:
    """Problems with one `frontend-refused` run; empty when the driver refused
    the options as the test says.

    Two shapes count as a refusal, nothing else:
    - the driver's: exit status 2, nothing on stdout, exactly one non-empty line
      on stderr, starting in column 0 with `cerastes-fe: error: `;
    - EDG's command-line error: exit status 4, nothing on stdout, and the three
      lines `Command-line error: <message>` (or `Command-line error #N: ...`),
      `1 catastrophic error detected in this compilation.` and `Compilation
      terminated.`.
    The expected substring must appear in the message line.  A run that is
    accepted (status 0 or 2 with diagnostics), crashes or times out, or prints
    anything else fails.
    """
    if run.returncode is None:
        return [f"cerastes-fe {run.error}"]
    if run.returncode < 0:
        return [f"cerastes-fe crashed (signal {-run.returncode})"]
    problems = []
    if run.stdout:
        problems.append("cerastes-fe printed on stdout (a refusal prints nothing there): "
                        f"{run.stdout.strip().splitlines()[0]}")
    lines = [l for l in run.stderr.split("\n") if l.strip()]
    if run.returncode == REFUSAL_STATUS:
        if len(lines) != 1 or not lines[0].startswith(REFUSAL_PREFIX):
            problems.append(f"exit status {REFUSAL_STATUS} but stderr is not exactly one line "
                            f"starting with `{REFUSAL_PREFIX}` (it may be an ordinary "
                            "compilation with errors): "
                            + (" | ".join(lines)[:300] or "(empty)"))
            return problems
        message = lines[0]
    elif run.returncode == EDG_CMDLINE_STATUS:
        if (len(lines) != 3 or not EDG_CMDLINE_RE.match(lines[0])
                or tuple(lines[1:]) != EDG_CMDLINE_TRAILER):
            problems.append(f"exit status {EDG_CMDLINE_STATUS} but stderr is not EDG's "
                            "command-line error (`Command-line error: ...` and its two "
                            "closing lines): " + (" | ".join(lines)[:300] or "(empty)"))
            return problems
        message = lines[0]
    else:
        return problems + [
            f"cerastes-fe exited with status {run.returncode}; a refusal is status "
            f"{REFUSAL_STATUS} (the driver) or {EDG_CMDLINE_STATUS} (EDG's command-line error)"
            + (": " + " | ".join(lines)[:300] if lines else "")]
    assert exp.refused is not None
    if exp.refused not in message:
        problems.append(f"the refusal does not contain `{exp.refused}`: {message}")
    return problems


def fe_output_problems(stderr: str, expected: list[ExpectedDiag], registry: TagRegistry,
                       filename: str) -> list[str]:
    """Problems with the EDG-format diagnostics of one run (the stderr of a
    `frontend-error` run or of a rejected `cerastes verify` run): output the
    parser does not know, fatal diagnostics, a summary line that disagrees with
    the errors printed, and every difference from the expected diagnostics."""
    parsed = parse_fe_diagnostics(stderr)
    problems = list(parsed.problems)
    for d in parsed.diags:
        if d.severity in _FE_FATAL:
            problems.append(f"{d.severity} always fails a test: "
                            f"{_describe(d, registry, filename)}")
    errors = sum(1 for d in parsed.diags if d.severity == "error")
    if parsed.summary_errors is None and errors:
        problems.append(f"{errors} errors were printed but there is no `N errors "
                        "detected` summary line (the front end did not finish?)")
    elif parsed.summary_errors is not None and parsed.summary_errors != errors:
        problems.append(f"the summary says {parsed.summary_errors} errors but {errors} "
                        "were parsed")
    return problems + compare_diags(expected, parsed.diags, registry, filename)


def evaluate_diags(run: ToolRun, exp: Expectation, registry: TagRegistry,
                   filename: str) -> list[str]:
    """Problems with one `frontend-error`/`-warning` run; empty when it passes."""
    if run.returncode is None:
        return [f"cerastes-fe {run.error}"]
    problems = []
    if run.returncode < 0:
        problems.append(f"cerastes-fe crashed (signal {-run.returncode})")
    if run.stdout:
        problems.append("cerastes-fe printed on stdout (a diagnostics test expects "
                        f"nothing there): {run.stdout.strip().splitlines()[0]}")
    problems += fe_output_problems(run.stderr, exp.diags, registry, filename)
    want = EDG_ERRORS_STATUS if any(d.severity == "error" for d in exp.diags) else 0
    if run.returncode >= 0 and run.returncode != want:
        problems.append(f"cerastes-fe exited with status {run.returncode}, expected {want} "
                        + ("(errors expected)" if want else "(no errors expected)"))
    return problems


# ---------------------------------------------------------------------------
# `cerastes verify` (`verified`, `error`, `rejected` in a C or C++ test)
# ---------------------------------------------------------------------------

# Exit statuses of `cerastes verify` (decision 0011 item 8).
VERIFY_OK = 0
VERIFY_ERRORS = 1
VERIFY_REJECTED = 2
VERIFY_TOOL_FAILURE = 3

# `<file>: verified (<n> functions; one translation unit: ...)`, and
# `<file>:<line>: error|note: <rest>`, in column 0.  The error's rest is
# `<category>: <message>`.  An EDG diagnostic (`"file", line N: error #id: ...`)
# matches neither.
_VERIFIED_LINE_RE = re.compile(
    r"^(?P<file>.+?): verified \((?P<n>[0-9]+) functions?; one translation unit: .+\)$")
_VERIFY_DIAG_RE = re.compile(
    r"^(?P<file>.+?):(?P<line>[1-9][0-9]*): (?P<kind>error|note): (?P<rest>.*)$")
_VERIFY_ERROR_REST_RE = re.compile(r"^(?P<category>[a-z][a-z0-9-]*): (?P<message>.*)$")
# Decision 0088 item 2: an internal check that failed beside the user's own errors, as a note behind them.  The driver's
# render_note prints this form; its text is fixed, and the harness's self-test reads the line the driver's own self-test
# prints.  Any line that holds the mark and does not have the whole form, at column 0, is a problem: a changed text, or a
# prefix or indentation, must not turn a note into ignored output.
_INTERNAL_NOTE_MARK = "an internal check of cerastes failed"
_INTERNAL_NOTE_LINE_RE = re.compile(
    r"(?P<file>.+?):(?P<line>[1-9][0-9]*): note: an internal check of cerastes failed as well: (?P<message>.+)"
    r" \(mend the errors of this function first; a note that stays without them is a bug in cerastes\)")


@dataclasses.dataclass
class ReportedNote:
    file: str
    line: int
    message: str
    raw: str


@dataclasses.dataclass
class VerifyParse:
    verified: list[str]  # the file named by each `verified` line
    functions: list[int]  # the number of functions of each `verified` line
    errors: list[ReportedError]
    problems: list[str]  # output that cannot be classified
    internal_notes: list[ReportedNote] = dataclasses.field(default_factory=list)


def internal_note_on_stderr(stderr: str) -> list[str]:
    """The problems of the internal notes printed on stderr: a note goes to stdout, behind the errors (0088 item 2a)."""
    return [f"an internal note on stderr (it goes to stdout, decision 0088 item 2a): {raw}"
            for raw in stderr.split("\n") if _INTERNAL_NOTE_MARK in raw]


def parse_verify_output(stdout: str, stderr: str, warnings_listed: bool = False) -> VerifyParse:
    """Parse the output of a `cerastes verify` run that ended with status 0 or 1.

    Decision 0011 item 9: the verdict line, the errors and their notes are on
    stdout, and nothing else is printed.  On stdout a `verified` line, an `error`
    line (a category outside DRIVER_CATEGORIES is category `unknown`, which no
    test accepts) and the `note` lines that follow an error are understood; blank
    lines and indented lines continue the previous line and are dropped.  A note
    with no error before it, an EDG diagnostic (they go to stderr), and any
    other line in column 0 are problems.  Anything on stderr is a problem: a
    verdict or an error there is on the wrong stream, and a front-end diagnostic
    (a warning in a test) is unexpected output, unless the test lists its warnings
    (`warnings_listed`: the caller compares stderr with them; decision 0025 item 4).

    Decision 0088 item 2: an internal note is collected in `internal_notes`, not dropped as a `note` of an error; it
    comes behind the last error, so an `error` line after it is a problem, and so is a line that begins like the note
    and does not have its form, or a note on stderr.
    """
    verified: list[str] = []
    functions: list[int] = []
    errors: list[ReportedError] = []
    problems: list[str] = []
    notes: list[ReportedNote] = []
    after_error = False
    for raw in stdout.split("\n"):
        if _INTERNAL_NOTE_MARK in raw:
            # before the continuation rule: an indented note is not dropped as a continuation of the line above
            after_error = False
            m = None if raw[:1] in (" ", "\t") else _INTERNAL_NOTE_LINE_RE.fullmatch(raw)
            if m is None:
                problems.append("a line that begins like an internal note and does not have its form (decision 0088 "
                                f"item 2a): {raw}")
            else:
                notes.append(ReportedNote(m.group("file"), int(m.group("line")), m.group("message"), raw))
            continue
        if not raw.strip() or raw[0] in " \t":
            continue
        if m := _VERIFY_DIAG_RE.match(raw):
            if m.group("kind") == "note":
                if not after_error:
                    problems.append(f"a `note:` line with no error before it: {raw}")
                continue
            after_error = True
            if notes:
                problems.append("an `error:` line behind an internal note (the notes come after the errors, decision "
                                f"0088 item 2a): {raw}")
            rest = _VERIFY_ERROR_REST_RE.match(m.group("rest"))
            if rest is None:
                problems.append(f"an `error:` line without `<category>: <message>`: {raw}")
                continue
            category = rest.group("category")
            reason = ""
            complaint = None
            if category not in DRIVER_CATEGORIES:
                complaint = f"unknown category `{category}`"
            elif category == FUNCTION_TYPE:
                row = function_type_row(rest.group("message"))
                if row is None:
                    complaint = (f"a `{FUNCTION_TYPE}` message that is not \"`f` does not satisfy `K`: "
                                 "[<row category>] <message>\"")
                else:
                    reason = row
            errors.append(ReportedError(
                category if complaint is None else UNKNOWN, reason,
                int(m.group("line")), m.group("file"),
                raw if complaint is None else f"{complaint}: {raw}"))
        elif m := _VERIFIED_LINE_RE.match(raw):
            after_error = False
            verified.append(m.group("file"))
            functions.append(int(m.group("n")))
        elif _FE_DIAG_RE.match(raw):
            after_error = False
            problems.append("a front-end diagnostic on stdout (diagnostics go to stderr, "
                            f"decision 0011 item 9): {raw}")
        else:
            after_error = False
            problems.append(f"unrecognized driver output: {raw}")
    for raw in ([] if warnings_listed else stderr.split("\n")):
        if not raw.strip() or raw[0] in " \t":
            continue
        if _VERIFY_DIAG_RE.match(raw) or _VERIFIED_LINE_RE.match(raw):
            problems.append(f"a verdict or error line on stderr (they go to stdout, decision "
                            f"0011 item 9): {raw}")
        elif _FE_DIAG_RE.match(raw):
            problems.append("a front-end diagnostic in a run that reached Silicon (a warning "
                            f"is unexpected output; tests are warning-free): {raw}")
        else:
            problems.append(f"unexpected output on stderr: {raw}")
    problems += internal_note_on_stderr(stderr)
    return VerifyParse(verified, functions, errors, problems, notes)


def compare_internal_notes(expected: list[ExpectedNote], reported: list[ReportedNote], test_file: str) -> list[str]:
    """Problems of one run's internal notes against the header's `internal-note` lines (decision 0088 item 2c): exact
    multisets of (line of the test file, whole message); the order and duplicates of the output are checked apart."""
    problems = []
    remaining = list(reported)
    missing = []
    for e in expected:
        hit = next((r for r in remaining if r.line == e.line and r.message == e.message and same_file(r.file, test_file)),
                   None)
        if hit is None:
            missing.append(e)
        else:
            remaining.remove(hit)
    for r in remaining:
        problems.append("an internal note that the header does not list (an internal check of cerastes failed; a note is "
                        "listed only for an entry that a record names, as `// expect: internal-note <message> @ L<n>`, "
                        f"decision 0088 item 2c): {r.raw}")
    problems += [f"the header expects an internal note that was not printed: {e}" for e in missing]
    return problems


def _verify_tail(run: ToolRun) -> str:
    """The first lines of what a failed run printed (stderr, else stdout)."""
    lines = [l for l in (run.stderr or run.stdout).split("\n") if l.strip()]
    return " | ".join(lines)[:300] if lines else "(no output)"


def evaluate_driver_refused(run: ToolRun, exp: Expectation) -> list[str]:
    """Problems with the `cerastes verify` run of a `driver-refused` test that ended by itself: empty when it is exit
    status 2, nothing on stdout and exactly one line on stderr, `cerastes: error: ...`, that holds the expected substring."""
    problems = []
    if run.returncode != VERIFY_REJECTED:
        problems.append(f"expected the driver to refuse (exit status {VERIFY_REJECTED}), but cerastes verify exited with "
                        f"status {run.returncode}: {_verify_tail(run)}")
    if run.stdout:
        problems.append("cerastes verify printed on stdout (a refusal prints nothing there): "
                        + run.stdout.strip().split("\n")[0])
    lines = [l for l in run.stderr.split("\n") if l]
    if len(lines) != 1 or not lines[0].startswith(DRIVER_ERROR_PREFIX):
        problems.append(f"a refusal is exactly one line `{DRIVER_ERROR_PREFIX}...` on stderr, found {len(lines)}: "
                        + " | ".join(lines[:3]))
    elif exp.refused not in lines[0]:
        problems.append(f"the refusal does not hold `{exp.refused}`: {lines[0]}")
    return problems


def evaluate_verify(run: ToolRun, exp: Expectation, registry: TagRegistry | None,
                    filename: str) -> list[str]:
    """Problems with one `cerastes verify` run of a `verified`, `error` or
    `rejected` test; empty when it passes.

    `filename` is the test path as given on the command line (the file of its
    own messages).  Exit status 3, any status other than 0 to 2, a crash and a
    timeout fail whatever the test expects.  `registry` names the EDG tags of a
    rejection (required for a `rejected` test) and of the listed `frontend-warning`
    lines of a `verified` or `error` test: then stderr must hold exactly those
    warnings (decision 0025 item 4); without such lines any warning fails.
    """
    if run.returncode is None:
        return [f"cerastes verify {run.error}"]
    if run.returncode < 0:
        return [f"cerastes verify crashed (signal {-run.returncode})"]
    code = run.returncode
    if exp.kind == "driver-refused":
        return evaluate_driver_refused(run, exp)
    if code == VERIFY_TOOL_FAILURE:
        return [f"cerastes verify failed (exit status {code}, a tool failure; it fails "
                f"whatever the test expects): {_verify_tail(run)}"]
    if code not in (VERIFY_OK, VERIFY_ERRORS, VERIFY_REJECTED):
        return [f"cerastes verify exited with status {code}, which is not one of 0 "
                f"(verified), 1 (errors), 2 (rejected): {_verify_tail(run)}"]

    if code == VERIFY_REJECTED:
        if exp.kind != "rejected":
            parsed = parse_fe_diagnostics(run.stderr)
            shown = [f"  {d.where()}: error #{d.id}: {d.message}"
                     for d in parsed.diags if d.severity == "error"]
            return ["expected " + ("verified" if exp.kind == "verified" else "verification "
                    "errors") + ", but the program was rejected (exit status 2):"] \
                + (shown or [f"  {_verify_tail(run)}"])
        assert registry is not None
        problems = internal_note_on_stderr(run.stderr)
        if run.stdout:
            problems.append("cerastes verify printed on stdout (a rejection prints "
                            f"nothing there): {run.stdout.strip().splitlines()[0]}")
        return problems + fe_output_problems(run.stderr, exp.diags, registry, filename)

    listed = bool(exp.diags)  # `frontend-warning` lines: stderr must hold exactly these warnings
    parsed = parse_verify_output(run.stdout, run.stderr, warnings_listed=listed)
    problems = list(parsed.problems)
    if listed:
        assert registry is not None
        problems += fe_output_problems(run.stderr, exp.diags, registry, filename)
    if code == VERIFY_OK:
        if parsed.errors:
            problems.append("exit status 0 but the output has `error:` lines")
        if parsed.internal_notes:
            problems.append("exit status 0 with an internal note (a note means status 1, decision 0088 item 2a)")
        if len(parsed.verified) != 1:
            problems.append(f"exit status 0 needs exactly one `{filename}: verified (...)` "
                            f"line, found {len(parsed.verified)}")
        else:
            if parsed.verified[0] != filename:
                problems.append(f"the `verified` line names {parsed.verified[0]}, not {filename}")
            if parsed.functions[0] < 1:
                problems.append("the `verified` line counts no function: nothing of the test "
                                "was verified")
        if exp.kind != "verified":
            problems.append("expected " + ("a rejection (exit status 2)" if exp.kind ==
                            "rejected" else "errors") + ", but the program verified")
        return problems

    # exit status 1
    if parsed.verified:
        problems.append("exit status 1 but the output has a `verified` line")
    if not parsed.errors:
        problems.append("exit status 1 but the output has no `error:` line")
    keys = [(e.file, e.line, e.category) for e in parsed.errors]
    if keys != sorted(keys):
        problems.append("the errors are not sorted by printed path (byte order), line and "
                        "category (byte order) (decision 0011 item 9): " + "; ".join(
                            f"{f}:{n}: {c}" for f, n, c in keys[:6]))
    lines = [e.message for e in parsed.errors]
    for twice in sorted({l for l in lines if lines.count(l) > 1}):
        problems.append(f"an error is printed twice (decision 0011 item 9): {twice}")
    note_keys = [(n.file, n.line, n.message) for n in parsed.internal_notes]
    if note_keys != sorted(note_keys):
        problems.append("the internal notes are not sorted by printed path, line and message (decision 0088 item 2a)")
    if len(set(note_keys)) != len(note_keys):
        problems.append("an internal note is printed twice (decision 0088 item 2a)")
    problems += compare_internal_notes(exp.internal_notes, parsed.internal_notes, filename)
    if exp.kind == "verified":
        problems.append("expected verified, but verification errors were reported:")
        problems += [f"  {e}" for e in parsed.errors]
    elif exp.kind == "rejected":
        problems.append("expected a rejection (exit status 2), but verification errors were "
                        "reported (exit status 1):")
        problems += [f"  {e}" for e in parsed.errors]
    else:
        problems += compare_errors(exp.errors, parsed.errors, filename)
    return problems


def time_limit_failure(run: ToolRun, exp: Expectation, registry: TagRegistry | None, filename: str) -> bool:
    """Whether a failed `cerastes verify` run failed only because Silicon reached the driver's time limit.

    Exit status 3, nothing on stdout, and on stderr the driver's line as the last one, after only the warnings the
    test lists (`frontend-warning`; none when it lists none).  A test that expects a rejection is never such a run:
    Silicon should not have been reached.  Everything else is False, so that a doubt is an ordinary failure.  The
    harness's own limit (`run.returncode` None), a signal and a crash are False too.
    """
    if run.returncode != VERIFY_TOOL_FAILURE or exp.kind not in ("verified", "error") or run.stdout.strip():
        return False
    lines = run.stderr.rstrip("\n").split("\n")
    if _DRIVER_TIME_LIMIT_RE.fullmatch(lines[-1]) is None:
        return False
    before = "".join(f"{line}\n" for line in lines[:-1])
    if not exp.diags:
        return not before
    # a listed warning that did not come is a failure of its own
    return registry is not None and not fe_output_problems(before, exp.diags, registry, filename)


def write_time_limit_report(path: Path, names: list[str]) -> None:
    """`--time-limit-report`: one line per run in `names`, written whole or not at all."""
    path.parent.mkdir(parents=True, exist_ok=True)
    handle = tempfile.NamedTemporaryFile("w", encoding="utf-8", errors="surrogateescape", dir=path.parent,
                                         prefix=f"{path.name}.", delete=False)
    try:
        with handle:
            handle.write("".join(f"{name}\n" for name in names))
        os.replace(handle.name, path)
    except BaseException:
        Path(handle.name).unlink(missing_ok=True)
        raise


def path_under_build(value: str) -> tuple[Path, bool]:
    """`value` (relative to the repository root) with every link and `..` resolved, and whether that is below
    build/.  Both of the options below destroy what they are given: nothing outside build/ is taken."""
    path = Path(value)
    path = (path if path.is_absolute() else ROOT / path).resolve()
    return path, (ROOT / "build").resolve() in path.parents


def time_limit_report_path(value: str) -> Path:
    """`--time-limit-report`: a file below build/, since a run removes it before anything else (a path outside
    build/ would be a test or a source that a mistyped command line loses)."""
    path, inside = path_under_build(value)
    if not inside:
        raise UsageError(f"--time-limit-report {value}: not a file under build/")
    return path


def alone_vpr_dir(value: str) -> Path:
    """`--vpr-dir`: a directory named `vpr` under build/, since a run empties it (reset_vpr_dir); not build/vpr,
    which the option exists to leave alone, nor anything below it (a run there is a file the lint does not expect)."""
    path, inside = path_under_build(value)
    default = (ROOT / "build" / "vpr").resolve()
    if path.name != "vpr" or not inside or path == default or default in path.parents:
        raise UsageError(f"--vpr-dir {value}: not a directory named `vpr` under build/ other than build/vpr "
                         "and what is below it")
    return path


def verify_command(env: dict[str, str], path: Path, mode: str, vpr: Path,
                   options: list[str] | tuple[str, ...] = (), timeout: int | None = None,
                   scale: int = 1) -> list[str]:
    """The `cerastes verify` command for one mode of a test (run from the root):
    VERIFY_COMMAND, else the program of CERASTES_VERIFY, then the test's `// verify-options:`, then
    `--timeout=<n>` for a long-running test (its `// timeout:`, decision 0057; every other test runs under
    the driver's own 300 s).  A `scale` above 1 (CERASTES_TIME_SCALE) multiplies the limit, and then every
    test gets the option."""
    base = VERIFY_COMMAND if VERIFY_COMMAND is not None else [env["CERASTES_VERIFY"]]
    if timeout is None:
        limit = [] if scale == 1 else [f"--timeout={DRIVER_TIMEOUT_S * scale}"]
    else:
        limit = [f"--timeout={timeout * scale}"]
    return [*base, "verify", rel(path), VERIFY_STD_OPTIONS[mode], f"--keep-vpr={rel(vpr)}", *options, *limit]


def verify_run_limit(exp: Expectation, scale: int = 1) -> int:
    """The harness's own limit for one `cerastes verify` run of a test: VERIFY_TIMEOUT_S, and for a
    long-running test its `timeout:` plus LONG_RUN_SLACK_S, so that the driver's `--timeout` is what ends a
    run that is too slow (exit 3), never the harness's cap.  Both are multiplied by `scale` (CERASTES_TIME_SCALE)."""
    return (VERIFY_TIMEOUT_S if exp.timeout is None else exp.timeout + LONG_RUN_SLACK_S) * scale


def vpr_path(path: Path, mode: str) -> Path:
    """Where `--keep-vpr` writes for `path` in `mode`: VPR_DIR/<repository-
    relative path>.<mode>.vpr (a test outside the repository goes under
    VPR_DIR/external/ with its absolute path)."""
    shown = rel(path)
    inside = not Path(shown).is_absolute()
    parts = Path(shown).parts if inside else ("external", *Path(shown).parts[1:])
    return VPR_DIR.joinpath(*parts[:-1], f"{parts[-1]}.{mode}.vpr")


def is_verify_test(path: Path, exp: Expectation | HeaderError) -> bool:
    """Whether the test runs `cerastes verify` (a C or C++ file with a verdict)."""
    return (isinstance(exp, Expectation) and path.suffix != ".vpr"
            and exp.kind in DRIVER_RUN_KINDS)


def vpr_expected(exp: Expectation) -> bool:
    """Whether a verify run of this test must leave Viper behind: it does when
    Silicon runs (exit status 0 or 1), not for a rejection (exit status 2)."""
    return exp.kind in ("verified", "error")


def vpr_problems(vpr: Path, filename: str | None = None,
                 headers: list[str] | tuple[str, ...] = ()) -> list[str]:
    """Problems with the `--keep-vpr` output of a run that ended with status 0 or
    1: the `.vpr` and its `.map` must exist and not be empty, and the map (tab-
    separated, the file the 4th field: encoding.md section 5) must have at least
    one entry in `filename`, the test file as given to the driver, so that a test
    none of whose bodies was verified (all skipped, or taken for system code)
    cannot pass.  `headers` are the helper headers with function bodies that the test
    includes: each needs an entry too, so a driver that skipped their bodies fails."""
    problems = []
    mapf = vpr.with_name(vpr.name + ".map")
    for f in (vpr, mapf):
        try:
            size = f.stat().st_size
        except OSError:
            problems.append(f"the driver did not write {rel(f)} (`--keep-vpr`)")
            continue
        if size == 0:
            problems.append(f"{rel(f)} is empty")
    if filename is not None and not problems:
        files = {line.split("\t")[3] for line in read_exact(mapf).split("\n")
                 if line.count("\t") >= 3}
        if not any(same_file(f, filename) for f in files):
            problems.append(f"{rel(mapf)} has no entry in {filename}: nothing of the test "
                            "was verified")
        for h in headers:
            if not any(same_file(f, h) for f in files):
                problems.append(f"{rel(mapf)} has no entry in {h}, a helper header with a "
                                f"function body that {filename} includes: its bodies were not "
                                "verified")
    return problems


def vpr_manifest(tests: list[tuple[Path, Expectation]]) -> list[str]:
    """The files (relative to VPR_DIR) that a run of `tests` must leave behind."""
    return sorted(vpr_path(f, m).relative_to(VPR_DIR).as_posix()
                  for f, e in tests if vpr_expected(e) for m in e.modes)


def make_run_id(manifest: list[str]) -> str:
    """`<UTC time>-<8 hex digits of the hash of the manifest's file list>`."""
    digest = hashlib.sha256("\n".join(manifest).encode()).hexdigest()[:8]
    now = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
    return f"{now}-{digest}"


_VPR_LOCKS: dict[Path, object] = {}


def release_vpr_locks() -> None:
    """Drop every lock this process holds (at exit; a self-test that holds several in temporary trees)."""
    for handle in _VPR_LOCKS.values():
        handle.close()
    _VPR_LOCKS.clear()


atexit.register(release_vpr_locks)


def lock_vpr_dir() -> None:
    """Take the exclusive lock on build/vpr for the rest of this process.  A run that will empty and fill build/vpr
    (every run that selects a test expecting Viper) must be the only one: a second run would empty it under the first,
    whose tests would then fail with "the driver did not write build/vpr/...".  The lock is a `flock` on
    `<VPR_DIR>.lock` (released when the process ends, however it ends); it is never waited for: a second run fails
    at once, naming the first.  A process that already holds it (a self-test calling main() twice) keeps it."""
    import fcntl
    path = VPR_DIR.with_name(VPR_DIR.name + ".lock")
    if path in _VPR_LOCKS:
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    handle = open(path, "a+")
    try:
        fcntl.flock(handle, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        handle.seek(0)
        pid = handle.read().strip() or "unknown"
        handle.close()
        raise UsageError(f"another run_tests.py is using {rel(VPR_DIR)} (pid {pid}); wait for it or stop it "
                         f"(the lock is {rel(path)})") from None
    handle.seek(0)
    handle.truncate()
    handle.write(f"{os.getpid()}\n")
    handle.flush()
    _VPR_LOCKS[path] = handle


def reset_vpr_dir(manifest: list[str], run_id: str) -> None:
    """Empty VPR_DIR (stale files cannot pass for this run's output) and write
    its MANIFEST: the run id line, then one file per line.  Refuses a directory
    that is not named `vpr`, so a bad patch of VPR_DIR cannot delete anything
    else."""
    if VPR_DIR.name != "vpr":
        raise UsageError(f"refusing to clear {VPR_DIR}: not a directory named `vpr`")
    if VPR_DIR.is_symlink() or VPR_DIR.is_file():
        VPR_DIR.unlink()
    elif VPR_DIR.exists():
        shutil.rmtree(VPR_DIR)
    VPR_DIR.mkdir(parents=True)
    (VPR_DIR / VPR_MANIFEST).write_text(f"{RUN_ID_PREFIX}{run_id}\n"
                                        + "".join(f"{line}\n" for line in manifest))


# ---------------------------------------------------------------------------
# Ordinary compilers (`expect: native-ok`)
# ---------------------------------------------------------------------------

NATIVE_STD = {"c++20": "c++20", "c23": "c23"}
NATIVE_LANG = {"c++20": "c++", "c23": "c"}
# What a compiler with the flags above must reject and accept (anti-vacuity
# canaries).  Both snippets are valid C and C++.
CANARY_FAIL = "int canary(void) { int unused = 0; return 1; }\n"
CANARY_PASS = "int canary(void) { return 1; }\n"
# An unknown scoped attribute is a warning for both compilers, so -Werror must
# reject it: that is what keeps a `[[cerastes::...]]` left in the source from
# passing as ordinary code.  Valid C23 and C++.
CANARY_ATTRIBUTE = "[[unreg_ns::x]] int canary_v;\n"
# The native clang: Apple clang on macOS, the LLVM clang of the Linux job elsewhere (decision 0031).
CLANG_FAMILY = "Apple clang" if sys.platform == "darwin" else "clang"
GCC_MISSING_NOTE = f"native-ok: GCC not installed; {CLANG_FAMILY} only"
SECOND_PASS_NOTE = f"native-ok: {CLANG_FAMILY} with libc++ only in the second pass (GCC cannot read libc++)"


@dataclasses.dataclass
class NativeCompiler:
    family: str  # CLANG_FAMILY or "GCC"
    cc: str
    cxx: str

    def exe(self, lang: str) -> str:
        return self.cxx if lang == "c++" else self.cc


@dataclasses.dataclass
class NativeSetup:
    include_dir: str
    # vlibc's `include/` (never `include/vlibc`, the shim directory, which would put vlibc's headers in front of the
    # system ones): `#include <vlibc/stdlib.h>` builds with ordinary compilers (decision 0046)
    vlibc_include_dir: str
    compilers: list[NativeCompiler]
    # canary problems, by (family, language); a compiler whose canary failed
    # fails every native-ok run instead of vouching for the files
    canary: dict[tuple[str, str], list[str]] = dataclasses.field(default_factory=dict)
    runs: dict[str, int] = dataclasses.field(default_factory=dict)  # family -> count
    lock: threading.Lock = dataclasses.field(default_factory=threading.Lock)
    note: str | None = None
    time_scale: int = 1  # CERASTES_TIME_SCALE
    # the C++ libraries of record 0083: GCC's major version; of each library the runs read, its row's (major, GCC
    # installation directory); and canary problems by (family, library)
    gcc_major: str | None = None
    rows: dict[str, tuple[str, str]] = dataclasses.field(default_factory=dict)
    library_canary: dict[tuple[str, str], list[str]] = dataclasses.field(default_factory=dict)


def vlibc_include_dir(env: dict[str, str]) -> str:
    """vlibc's `include/` directory for ordinary compilers: under CERASTES_VLIBC_DIR (build/env.sh: the pinned
    checkout, or CERASTES_VLIBC_SRC's), else third_party/vlibc.  A directory without `vlibc/` is a usage error."""
    root = env.get("CERASTES_VLIBC_DIR") or str(ROOT / "third_party" / "vlibc")
    include = Path(root) / "include"
    if not (include / "vlibc").is_dir():
        raise UsageError(f"{include} has no vlibc/ directory (is third_party/vlibc initialized? "
                         "run scripts/bootstrap.sh)")
    return str(include)


def native_command(exe: str, lang: str, mode: str, include_dir: str, vlibc_include: str,
                   path: str, system_fixture: bool = False, library_flags: "tuple[str, ...]" = ()) -> list[str]:
    """The ordinary-compiler check of one file in one mode.  `__CERASTES__` is
    undefined so that <cerastes.h> expands the annotations to nothing.  vlibc's
    `include/` is on the path for `<vlibc/...>`; the shim directory is not.  A test that
    names the system fixture (record 0075 item 10 (l)) gets its directory as a system one,
    as `cerastes verify` does.  `library_flags` (native_library_flags) choose the C++ library of a tied test or of the
    second pass."""
    fixture = ["-isystem", str(SYSTEM_FIXTURE_DIR)] if system_fixture else []
    return [exe, "-x", lang, f"-std={NATIVE_STD[mode]}", *library_flags, "-Wall", "-Wextra", "-Werror",
            "-U__CERASTES__", "-I", include_dir, "-I", vlibc_include, *fixture, "-c", "-o", "/dev/null", path]


@functools.lru_cache(maxsize=1)
def sdk_root(timeout: int = NATIVE_VERSION_TIMEOUT_S) -> str | None:
    """The macOS SDK (`xcrun --show-sdk-path`); Apple clang run by its real
    path, not through the /usr/bin shim, needs SDKROOT to find the C++ library."""
    if sys.platform != "darwin":
        return None
    try:
        proc = subprocess.run(["xcrun", "--show-sdk-path"], capture_output=True, text=True,
                              timeout=timeout)
    except (OSError, subprocess.TimeoutExpired):
        return None
    return proc.stdout.strip() or None if proc.returncode == 0 else None


def native_env(env: dict[str, str], family: str, scale: int = 1) -> dict[str, str]:
    out = dict(env)
    if family == "Apple clang" and not out.get("SDKROOT") and (sdk := sdk_root(NATIVE_VERSION_TIMEOUT_S * scale)):
        out["SDKROOT"] = sdk
    return out


def banner_problem(family: str, version_output: str) -> str | None:
    """Why `--version` output does not look like `family`, or None."""
    first = version_output.strip().splitlines()[0] if version_output.strip() else ""
    if family == "Apple clang":
        ok = "Apple clang" in first
    elif family == "clang":
        ok = re.search(r"\bclang version\b", first) is not None
    else:
        # Homebrew's first line says GCC; Ubuntu's ("gcc-16 (Ubuntu 16-20260322-1ubuntu1) 16.0.1") does not, and
        # the FSF's copyright line that follows it is what identifies GCC there (decision 0031)
        lines = version_output.strip().splitlines()
        second = lines[1] if len(lines) > 1 else ""
        ok = ((re.search(r"\bGCC\b", first) is not None or "Free Software Foundation" in second)
              and "clang" not in first.lower())
    return None if ok else f"`--version` does not say {family}: {first!r}"


def native_canary(comp: NativeCompiler, lang: str, mode: str, setup_env: dict[str, str],
                  include_dir: str, vlibc_include: str, scale: int = 1) -> list[str]:
    """Anti-vacuity canary for one compiler and language: its banner is the
    expected family, a snippet that is fine compiles silently, and a snippet
    with an unused variable and one with an unknown scoped attribute are
    rejected by the same flags.  A compiler that
    accepts everything (or nothing) cannot vouch for a test."""
    exe = comp.exe(lang)
    cenv = native_env(setup_env, comp.family, scale)
    run = run_tool([exe, "--version"], cenv, NATIVE_VERSION_TIMEOUT_S * scale)
    if run.returncode is None:
        return [f"{comp.family} ({lang}): `{exe} --version` {run.error}"]
    if run.returncode != 0:
        return [f"{comp.family} ({lang}): `{exe} --version` exited with status "
                f"{run.returncode}"]
    if (why := banner_problem(comp.family, run.stdout)) is not None:
        return [f"{comp.family} ({lang}): {why}"]
    suffix = ".cpp" if lang == "c++" else ".c"
    problems = []
    with tempfile.TemporaryDirectory() as tmp:
        for name, snippet in (("canary_pass", CANARY_PASS), ("canary_fail", CANARY_FAIL),
                              ("canary_attribute", CANARY_ATTRIBUTE)):
            f = Path(tmp) / (name + suffix)
            f.write_text(snippet)
            run = run_tool(native_command(exe, lang, mode, include_dir, vlibc_include, str(f)), cenv,
                           NATIVE_TIMEOUT_S * scale)
            if run.returncode is None:
                return [f"{comp.family} ({lang}): canary {run.error}"]
            if name == "canary_pass" and (run.returncode != 0 or run.stdout or run.stderr):
                shown = (run.stderr or run.stdout).strip().splitlines()[:1]
                problems.append(f"{comp.family} ({lang}): a clean snippet did not compile "
                                f"silently (status {run.returncode}): {shown}")
            if name == "canary_fail" and (run.returncode == 0 or not (run.stderr or run.stdout)):
                problems.append(f"{comp.family} ({lang}): an unused variable was not "
                                "rejected by -Wall -Wextra -Werror (a vacuous check)")
            if name == "canary_attribute" and (run.returncode == 0
                                               or not (run.stderr or run.stdout)):
                problems.append(f"{comp.family} ({lang}): an unknown scoped attribute "
                                "([[unreg_ns::x]]) was not rejected by -Wall -Wextra -Werror")
    return problems


def native_library_flags(setup: NativeSetup, family: str, library: str) -> "tuple[str, ...] | None":
    """The flags that make the compiler of `family` read `library` in C++, None when it cannot vouch for it (record 0083 item
    9): clang reads libc++ with `-stdlib=libc++` and a libstdc++ with the `--gcc-install-dir=` of the library's row, the one
    the front end reads; GCC reads only its own libstdc++, so it takes part only where the library is libstdc++ of GCC's
    major version."""
    base = library.partition("-")[0]
    major, directory = setup.rows[library]
    if family == "GCC":
        if base != "libstdc++" or (setup.gcc_major is not None and setup.gcc_major != major):
            return None
        return ()  # an unknown gcc_major stays in: its library canary fails
    if base == "libc++":
        return ("-stdlib=libc++",)
    return ("-stdlib=libstdc++", f"--gcc-install-dir={directory}")


def library_canary_text(library: str, major: str) -> str:
    """A translation unit that compiles only where the compiler reads `library`, of the major version `major`."""
    if library.partition("-")[0] == "libc++":
        condition = f"!defined(_LIBCPP_VERSION) || _LIBCPP_VERSION / 10000 != {major}"
    else:
        condition = f"!defined(_GLIBCXX_RELEASE) || _GLIBCXX_RELEASE != {major}"
    return f"#include <cstddef>\n#if {condition}\n#error not the library {library}\n#endif\nint canary_v;\n"


def library_row(env: dict[str, str], library: str) -> tuple[str, str]:
    """(major, GCC installation directory) of a row of the table; a table without them is a usage error."""
    major = env.get(library_variable(library, "MAJOR"), "")
    directory = env.get(library_variable(library, "GCC_INSTALL_DIR"), "")
    if not major.isdigit() or (library.partition("-")[0] == "libstdc++" and not directory):
        raise UsageError(f"build/env.sh does not describe the library {library} ({library_variable(library, 'MAJOR')}, "
                         f"{library_variable(library, 'GCC_INSTALL_DIR')}); run scripts/bootstrap.sh")
    return major, directory


def prepare_libraries(setup: NativeSetup, env: dict[str, str], libraries: list[str]) -> list[Outcome]:
    """The library canaries: for each library the selected native-ok runs read and each compiler that can, one snippet
    that compiles only under that library with the flags those runs use."""
    setup.rows = {library: library_row(env, library) for library in libraries}
    gcc = next((c for c in setup.compilers if c.family == "GCC"), None)
    if gcc is not None and any(l.startswith("libstdc++") for l in libraries):
        run = run_tool([gcc.cxx, "-dumpversion"], native_env(env, gcc.family, setup.time_scale),
                       NATIVE_VERSION_TIMEOUT_S * setup.time_scale)
        major = run.stdout.strip().partition(".")[0]
        setup.gcc_major = major if run.returncode == 0 and major.isdigit() else None
    outcomes = []
    for library in libraries:
        for comp in setup.compilers:
            flags = native_library_flags(setup, comp.family, library)
            if flags is None:
                continue
            name = f"{comp.family} (c++, {library})"
            problems = []
            if comp.family == "GCC" and setup.gcc_major is None:
                problems.append(f"{name}: `{comp.cxx} -dumpversion` gives no version")
            else:
                with tempfile.TemporaryDirectory() as tmp:
                    f = Path(tmp) / "canary_library.cpp"
                    f.write_text(library_canary_text(library, setup.rows[library][0]))
                    run = run_tool(native_command(comp.cxx, "c++", "c++20", setup.include_dir, setup.vlibc_include_dir,
                                                  str(f), library_flags=flags),
                                   native_env(env, comp.family, setup.time_scale), NATIVE_TIMEOUT_S * setup.time_scale)
                if run.returncode != 0 or run.stdout or run.stderr:
                    shown = run.error or (run.stderr or run.stdout).strip().splitlines()[:1]
                    problems.append(f"{name}: the compiler does not read {library} with {' '.join(flags) or 'no flag'}: "
                                    f"{shown}")
            setup.library_canary[(comp.family, library)] = problems
            outcomes.append(Outcome(f"canary native-ok [{comp.family}, c++, {library}]", problems))
    return outcomes


def prepare_native(env: dict[str, str], tests: list[tuple[Path, Expectation]],
                   scale: int = 1, second_pass: str | None = None) -> tuple[NativeSetup, list[Outcome]]:
    """The compilers named in `env` for the selected native-ok tests, with a
    canary Outcome per compiler and language that those tests use."""
    for name in ("CERASTES_CLANG_CC", "CERASTES_CLANG_CXX", "CERASTES_INCLUDE_DIR"):
        require(env, name)
    missing = [n for n in ("CERASTES_GCC_CC", "CERASTES_GCC_CXX") if n not in env]
    if missing:
        raise UsageError(f"{', '.join(missing)} not set (an empty value means GCC is not "
                         "installed); run scripts/bootstrap.sh first")
    compilers = [NativeCompiler(CLANG_FAMILY, env["CERASTES_CLANG_CC"],
                                env["CERASTES_CLANG_CXX"])]
    gcc_cc, gcc_cxx = env["CERASTES_GCC_CC"], env["CERASTES_GCC_CXX"]
    setup = NativeSetup(env["CERASTES_INCLUDE_DIR"], vlibc_include_dir(env), compilers, time_scale=scale)
    if bool(gcc_cc) != bool(gcc_cxx):
        raise UsageError("CERASTES_GCC_CC and CERASTES_GCC_CXX must both be set or both "
                         "empty; run scripts/bootstrap.sh")
    if second_pass is not None:
        setup.note = SECOND_PASS_NOTE  # no GCC at all, so no GCC canary either
    elif gcc_cc:
        compilers.append(NativeCompiler("GCC", gcc_cc, gcc_cxx))
    else:
        setup.note = GCC_MISSING_NOTE
    used = {(NATIVE_LANG[m], m) for _, exp in tests for m in exp.modes}
    outcomes = []
    for comp in compilers:
        for lang, mode in sorted(used):
            problems = native_canary(comp, lang, mode, env, setup.include_dir, setup.vlibc_include_dir, scale)
            setup.canary[(comp.family, lang)] = problems
            outcomes.append(Outcome(f"canary native-ok [{comp.family}, {lang}]", problems))
    libraries = sorted({l for _, exp in tests if "c++20" in exp.modes and (l := tied_library(exp) or second_pass)})
    if libraries:
        outcomes += prepare_libraries(setup, env, libraries)
    return setup, outcomes


def run_native(path: Path, exp: Expectation, env: dict[str, str],
               setup: NativeSetup, second_pass: str | None = None) -> list[Outcome]:
    outcomes = []
    for mode in exp.modes:
        lang = NATIVE_LANG[mode]
        library = (tied_library(exp) or second_pass) if lang == "c++" else None
        for comp in setup.compilers:
            flags = () if library is None else native_library_flags(setup, comp.family, library)
            if flags is None:
                continue  # this compiler cannot read the library (GCC and libc++, or another major version)
            name = f"{rel(path)} [{run_label(mode, second_pass)}] native-ok: {comp.family}"
            canary = setup.canary.get((comp.family, lang), [])
            if library is not None:
                canary = canary + setup.library_canary.get((comp.family, library), [])
            if canary:
                outcomes.append(Outcome(name, [f"the {comp.family} canary failed, so its "
                                               "result means nothing:", *canary]))
                continue
            with setup.lock:
                setup.runs[comp.family] = setup.runs.get(comp.family, 0) + 1
            cmd = native_command(comp.exe(lang), lang, mode, setup.include_dir, setup.vlibc_include_dir, rel(path),
                                 system_fixture=SYSTEM_FIXTURE_OPTION in exp.verify_options, library_flags=flags)
            run = run_tool(cmd, native_env(env, comp.family, setup.time_scale), NATIVE_TIMEOUT_S * setup.time_scale)
            output = run.stdout + run.stderr
            problems = []
            if run.returncode is None:
                problems.append(f"{comp.family} {run.error}")
            else:
                if run.returncode != 0:
                    problems.append(f"{comp.family} rejected the file (exit status "
                                    f"{run.returncode}); an annotated test must build with "
                                    "ordinary compilers")
                if output.strip():
                    problems.append(f"{comp.family} printed diagnostics (-Wall -Wextra "
                                    "-Werror, no __CERASTES__):")
                    problems += [f"  {l}" for l in output.rstrip().splitlines()]
            outcomes.append(Outcome(name, problems, output))
    return outcomes


# ---------------------------------------------------------------------------
# The EDG tree (decision 0005)
# ---------------------------------------------------------------------------

def edg_stamp_problem(root: Path | None = None,
                      caller: dict[str, str] | None = None) -> str | None:
    """Why the EDG tools were not built from the active tree as it is now, or
    None: the same test as `edg_tree.py describe --verify-build` (the stamp of
    the active kind equals the stamp of the tree and of the cerastes
    configuration now), so a stale binary cannot run the tests."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    try:
        import edg_tree
    finally:
        sys.path.pop(0)
    status, _out, err = edg_tree.describe(
        str(ROOT if root is None else root), verify_build=True,
        env=dict(os.environ) if caller is None else caller)
    if status == 0:
        return None
    problems = [l[len("error: "):] if l.startswith("error: ") else l
                for l in err if not l.startswith("warning: ")]
    return "; ".join(problems) or "the EDG tree check failed"


def edg_tree_problem(env_sh: Path | None = None,
                     caller: dict[str, str] | None = None) -> str | None:
    """Why the tools of build/env.sh are not for the tree `CERASTES_EDG_SRC`
    selects (a relative `CERASTES_EDG_SRC` is refused too), or None.  `caller` is the environment of the caller (default:
    os.environ); the selection is made from it, before env.sh is read, so an
    inherited variable cannot hide a mismatch.  Unset or empty selects
    third_party/edg.  A missing env.sh is not a mismatch (require() reports it).
    """
    env_sh = env_sh_path() if env_sh is None else env_sh
    caller = dict(os.environ) if caller is None else caller
    value = caller.get("CERASTES_EDG_SRC")
    if value and not value.startswith("/"):
        return (f"CERASTES_EDG_SRC={value} is a relative path; use an absolute path "
                "(decision 0005)")
    if not env_sh.is_file():
        return None
    selected = value or str(ROOT / "third_party" / "edg")
    requested = os.path.realpath(selected)
    active = None
    for line in env_sh.read_text().splitlines():
        if m := re.match(r'^export CERASTES_EDG_SRC_ACTIVE="(.*)"$', line):
            active = m.group(1)
    if not active:
        return ("build/env.sh does not name its EDG tree (CERASTES_EDG_SRC_ACTIVE is "
                "missing); run scripts/bootstrap.sh")
    if os.path.realpath(active) != requested:
        return (f"build/env.sh is for {active} but CERASTES_EDG_SRC selects "
                f"{requested}; run scripts/bootstrap.sh")
    return None


# ---------------------------------------------------------------------------
# Runners
# ---------------------------------------------------------------------------

@dataclasses.dataclass
class Outcome:
    name: str
    problems: list[str]
    output: str = ""
    label: str | None = None  # status shown instead of PASS (UPDATED, ...)
    notes: list[str] = dataclasses.field(default_factory=list)  # not failures
    time_limit: bool = False  # failed only because Silicon reached the driver's time limit (time_limit_failure)


@dataclasses.dataclass
class RunOptions:
    verbose: bool = False
    update_golden: bool = False
    native: NativeSetup | None = None  # the compilers of the native-ok checks
    registry: TagRegistry | None = None  # the tags of the frontend-error checks
    unselected: frozenset[Path] = frozenset()  # resolved tests whose Silicon runs the PR tier leaves out
    time_scale: int = 1  # CERASTES_TIME_SCALE: every time limit is multiplied by it
    second_pass: str | None = None  # `--stdlib=`: the library every C++ command names
    library: str | None = None  # `libc++` or `libstdc++`: whose goldens the C++ runs read; None: unknown
    # (wall seconds, test, mode) of each `cerastes verify` run, for the list of the slowest ones
    verify_times: list[tuple[float, str, str]] = dataclasses.field(default_factory=list)


# ---------------------------------------------------------------------------
# A CI profile's exclusions (decision 0053 item 7)
# ---------------------------------------------------------------------------

PROFILE_VARIABLE = "CERASTES_CI_PROFILE"
DIVERGES = "DIVERGES"


@dataclasses.dataclass(frozen=True)
class Exclusion:
    test: Path  # resolved
    mode: str | None
    reason: str


def profile_exclusions(environ: "dict[str, str] | os._Environ[str] | None" = None,
                       toolchains: Path | None = None) -> tuple[str | None, list[Exclusion]]:
    """The profile CERASTES_CI_PROFILE names and its exclusions; (None, []) when it is unset or
    empty.  A name that is not a profile, or a profile file that does not validate, is a usage
    error."""
    environ = os.environ if environ is None else environ
    name = environ.get(PROFILE_VARIABLE, "")
    if not name:
        return None, []
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    try:
        import ci_profile
    finally:
        sys.path.pop(0)
    try:
        profile = ci_profile.profile(name, toolchains or ci_profile.TOOLCHAINS)
    except ci_profile.ProfileError as err:
        raise UsageError(f"{PROFILE_VARIABLE}={name}: {err}") from err
    return name, [Exclusion((ROOT / e["test"]).resolve(), e.get("mode"), e["reason"])
                  for e in profile.get("exclusions", [])]


def apply_exclusions(path: Path, outcomes: list[Outcome], exclusions: list[Exclusion],
                     profile: str | None) -> list[Outcome]:
    """The outcomes of `path` under its profile's exclusions: a failing run that an exclusion
    covers becomes DIVERGES (passed, the problems kept as notes); an exclusion none of whose runs
    fails adds a failure."""
    mine = [e for e in exclusions if e.test == path.resolve()]
    if not mine:
        return outcomes

    def covering(o: Outcome) -> Exclusion | None:
        return next((e for e in mine if e.mode is None or f"[{e.mode}]" in o.name), None)
    out, diverged = [], set()
    for o in outcomes:
        e = covering(o)
        if e is not None and o.problems:
            diverged.add(e)
            out.append(Outcome(o.name, [], o.output, DIVERGES,
                               [f"profile {profile}: {e.reason}"] + o.problems + o.notes))
        else:
            out.append(o)
    for e in mine:
        if e not in diverged:
            what = f"{rel(path)}" + (f" [{e.mode}]" if e.mode else "")
            out.append(Outcome(what, [f"no run fails on the profile {profile}: remove its exclusion from "
                                      f"scripts/ci_toolchains.toml (decision 0053 item 7)"]))
    return out


ENV_SH: Path | None = None  # the env file; None: ROOT/build/env.sh (self-tests point it elsewhere)
_ignored_inherited: set[str] = set()


def env_sh_path() -> Path:
    return ENV_SH if ENV_SH is not None else ROOT / "build" / "env.sh"


def load_env() -> dict[str, str]:
    """The environment with build/env.sh applied (without a shell).

    build/env.sh is authoritative, as it is for the scripts that source it:
    every variable it defines takes its value from the file, and an inherited
    value that differs (an empty CERASTES_GCC_CC, a foreign CERASTES_EDG_GEN or
    CERASTES_INCLUDE_DIR) is ignored with one note on stderr, so that the
    environment of the shell cannot silently change which compilers, tag
    tables or include directory a test run uses.  Variables the file does not
    define (PATH, SDKROOT, ...) are inherited.
    """
    env = dict(os.environ)
    env_sh = env_sh_path()
    if env_sh.exists():
        for line in env_sh.read_text().splitlines():
            if m := re.match(r'^export (\w+)="(.*)"$', line):
                name, value = m.group(1), m.group(2)
                if name in env and env[name] != value and name not in _ignored_inherited:
                    _ignored_inherited.add(name)
                    print(f"run_tests.py: note: ignoring the inherited {name}={env[name]!r}; "
                          f"{env_sh} defines {name}={value!r} and is authoritative",
                          file=sys.stderr)
                env[name] = value
    return env


def require(env: dict[str, str], *names: str) -> None:
    missing = [n for n in names if not env.get(n)]
    if missing:
        raise UsageError(f"{', '.join(missing)} not set; run scripts/bootstrap.sh first")


# The longest a read of the process table (`ps`) may take, and the longest the harness waits for a tool it has killed: every wait of the kill is bounded
# (a machine out of memory or of processes is where the kill matters, and where `ps` may hang or fail).
PS_TIMEOUT_S = 5
KILL_WAIT_S = 30


def process_table() -> list[tuple[int, int, int, int | None]]:
    """(pid, ppid, pgid, sid) of every process, from `ps`; an empty list where `ps` cannot be run (or takes more than `PS_TIMEOUT_S`).
    Where `ps` has no `sid` keyword (macOS is read so: [I], unverified; its `sess` is a kernel pointer in BSD ps) the session id is
    asked of each process with `os.getsid` (None for a process that is gone or that the kernel refuses).  The `ps` that reads the table is
    not in it (it would be a new child at every read of a sweep that runs until it finds nothing new)."""
    for columns, with_sid in (("pid=,ppid=,pgid=,sid=", True), ("pid=,ppid=,pgid=", False)):
        try:
            with subprocess.Popen(["ps", "-A", "-o", columns], stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                  stdin=subprocess.DEVNULL, text=True) as ps:
                try:
                    stdout, _stderr = ps.communicate(timeout=PS_TIMEOUT_S)
                except subprocess.TimeoutExpired:
                    ps.kill()
                    ps.communicate()
                    return []
        except (OSError, subprocess.SubprocessError):
            return []
        if ps.returncode != 0:
            continue
        rows = []
        for line in stdout.splitlines():
            words = line.split()
            if len(words) == (4 if with_sid else 3) and all(w.lstrip("-").isdigit() for w in words):
                if int(words[0]) != ps.pid:
                    rows.append((int(words[0]), int(words[1]), int(words[2]), int(words[3]) if with_sid else session_of(int(words[0]))))
        return rows
    return []


def session_of(pid: int) -> int | None:
    """The session id of `pid` from the kernel (for a `ps` without a session column); None if it is gone or the call is refused."""
    try:
        return os.getsid(pid)
    except (OSError, AttributeError):
        return None


def kill_process_group(pgid: int) -> None:
    """SIGKILL to every process of the group `pgid` (a group is gone when nothing is left in it: not an error).  Never the
    caller's own group."""
    if pgid <= 1 or pgid == os.getpgrp():
        return
    try:
        os.killpg(pgid, signal.SIGKILL)
    except (ProcessLookupError, PermissionError):
        pass


# The most rounds of `kill_process_tree`'s read-and-kill: it stops at the first read that finds nothing new, this only bounds a tree that
# starts processes as fast as they are killed.
KILL_SWEEPS = 10


def kill_process_tree(root: int, reaped: bool = False) -> None:
    """Kills everything that `root` started, in rounds: `root` (unless `reaped`: the caller has already waited for it, its pid may be
    anyone's), every process of its session and of its group (`sid == root`: the tool leads a session of its own, and what it starts stays in it, orphaned or
    not, until it calls `setsid` itself), every descendant of those, and the group of each.  A tool that is killed cannot clean up after
    itself (`cerastes verify` starts Silicon in a group of its own, and Silicon starts z3: a driver that dies leaves both), and a process
    that a victim starts between the read of the table and its death is not in that table: the table is read again, and what it
    shows that this call has not killed is killed, until a read shows nothing new (at most `KILL_SWEEPS` rounds, each read at most `PS_TIMEOUT_S`).
    The tool's own process group, and its pid unless `reaped`, are killed in the first round whatever the table shows (a `ps` that is missing,
    fails or hangs must not leave the tool running past its timeout); the table is read before that kill, because a killed tool's children
    are reparented and no longer lead back to it.
    `root` is the caller's own pid (`stop_everything`): then only its descendants are killed, never its session or group (a `set -m` pipeline
    `harness | tee` puts `tee` in the group the harness leads: it is not the harness's to kill), never the caller, and never a child that the
    process already had when `install_stop_handlers` ran, nor what descends from it (`harness > >(tee log)`: bash starts the reader of the
    process substitution from the process that then becomes the harness, so `tee` is that process's child, started before the harness).
    What this cannot reach: a process that has called `setsid` itself and has been orphaned (it is in no session or tree of `root`), and a
    SIGKILL of the harness, which runs nothing (the tools then end by themselves: Silicon's own timeout)."""
    if root <= 1:
        return
    own = root == os.getpid()
    killed: set[int] = set()
    for sweep in range(KILL_SWEEPS):
        rows = process_table()
        children: dict[int, list[int]] = {}
        for pid, ppid, _pgid, _sid in rows:
            children.setdefault(ppid, []).append(pid)
        victims: set[int] = set()
        if own:
            # (the children the process had when it installed its stop handlers are not the harness's: `harness > >(tee log)` makes `tee` one)
            victims.update(pid for pid in children.get(root, ()) if pid not in _INHERITED_CHILDREN)
        else:
            # (a table without session ids finds the tool's group, which the kernel's `getsid` then adds to the session's)
            victims.update(pid for pid, _ppid, pgid, sid in rows if sid == root or pgid == root)
            if not reaped:
                victims.add(root)
        stack = list(victims)
        while stack:
            for child in children.get(stack.pop(), ()):
                if child not in victims:
                    victims.add(child)
                    stack.append(child)
        victims.discard(1)
        victims.discard(os.getpid())
        if own:
            victims -= _INHERITED_CHILDREN
        new = victims - killed
        if sweep == 0 and not own:
            kill_process_group(root)
        if not new:
            return
        for group in {pgid for pid, _ppid, pgid, _sid in rows if pid in victims}:
            kill_process_group(group)
        for pid in new:
            try:
                os.kill(pid, signal.SIGKILL)
            except (ProcessLookupError, PermissionError):
                pass
        killed |= victims


def reap_bounded(wait) -> None:
    """Runs `wait(timeout)` (a tool's `wait`) for at most `KILL_WAIT_S`; a tool that does not die is reported on stderr and left."""
    try:
        wait(KILL_WAIT_S)
    except subprocess.TimeoutExpired:
        print(f"run_tests.py: warning: a killed tool did not exit in {KILL_WAIT_S}s; not waiting for it", file=sys.stderr)


def wait4_bounded(pid: int):
    """`os.wait4(pid, 0)` for a process that has been killed, for at most `KILL_WAIT_S` (polling); None if it is not reaped by then or is not a child."""
    deadline = None if KILL_WAIT_S is None else time.monotonic() + KILL_WAIT_S
    while True:
        try:
            done = os.wait4(pid, os.WNOHANG)
        except ChildProcessError:
            return None
        if done[0] == pid:
            return done
        if deadline is not None and time.monotonic() >= deadline:
            print(f"run_tests.py: warning: a killed tool did not exit in {KILL_WAIT_S}s; not waiting for it", file=sys.stderr)
            return None
        time.sleep(0.01)


# The groups of the tools this process has started and not yet reaped, for `stop_everything`: the harness gets SIGTERM or SIGINT while
# tools run in sessions of their own, where the signal does not reach them.
_LIVE_GROUPS: set[int] = set()
_LIVE_LOCK = threading.RLock()
_STOPPING = False


def start_tracked(cmd: list[str], **popen_options) -> subprocess.Popen:
    """Starts a tool in a session of its own and records its group for `stop_everything` (`untrack_group` when it is reaped).  Refused
    (KeyboardInterrupt) once the process is stopping: a worker thread must not start a tool after the sweep."""
    with _LIVE_LOCK:
        if _STOPPING:
            raise KeyboardInterrupt
        proc = subprocess.Popen(cmd, start_new_session=True, **popen_options)
        _LIVE_GROUPS.add(proc.pid)
    return proc


def untrack_group(pid: int) -> None:
    with _LIVE_LOCK:
        _LIVE_GROUPS.discard(pid)


# The children this process already had when `install_stop_handlers` ran: not started by the harness, so a stop leaves them (and their
# descendants) alone.  An un-reaped child keeps its pid until this process exits (the harness never waits for a child it did not start), so a
# pid in the set cannot be reused by one of the harness's own tools.
_INHERITED_CHILDREN: frozenset[int] = frozenset()


def stop_everything(signum: int, _frame=None) -> None:
    """The handler of SIGTERM, SIGINT and SIGHUP in a harness process (installed by `install_stop_handlers`, from a tool's `__main__` only):
    kills the tree of every tool still running, and every other descendant of this process that it started (never the other members of its
    own process group or session: the harness at the head of a `set -m` pipeline does not own `tee`; never a child it already had when the
    handlers were installed: the reader of a `> >(tee log)` is one), then exits with the usual status of the signal
    (128 + its number) without unwinding: a worker thread must not start another tool.  Verdicts and output are untouched: a stopped run has none."""
    global _STOPPING
    with _LIVE_LOCK:
        _STOPPING = True
        live = sorted(_LIVE_GROUPS)
    for pid in live:
        kill_process_tree(pid)
    kill_process_tree(os.getpid())
    for stream in (sys.stdout, sys.stderr):
        try:
            stream.flush()
        except (OSError, ValueError):
            pass
    os._exit(128 + signum)


def install_stop_handlers() -> None:
    """Routes SIGTERM, SIGINT and SIGHUP to `stop_everything` (main thread only; a no-op elsewhere), and records the children the process
    already has (call it before any tool is started): a stop leaves those, and what descends from them, alone."""
    global _INHERITED_CHILDREN
    if threading.current_thread() is not threading.main_thread():
        return
    me = os.getpid()
    _INHERITED_CHILDREN = frozenset(pid for pid, ppid, _pgid, _sid in process_table() if ppid == me)
    for name in ("SIGTERM", "SIGINT", "SIGHUP"):
        if hasattr(signal, name):
            signal.signal(getattr(signal, name), stop_everything)


def run_in_group(cmd: list[str], env: dict[str, str], timeout: int, cwd: Path | None = None,
                 text: bool = False) -> subprocess.CompletedProcess:
    """`subprocess.run(cmd, capture_output=True, timeout=timeout)` that leaves nothing behind.  The tool starts in a session
    of its own, and everything left in that session, and everything those processes started, is killed once the tool has
    exited (a z3 that outlives its Silicon, a Silicon that outlives the driver, in a group of its own or not, is killed before the
    output is read) and the whole tree on a timeout or an interrupt, where plain `subprocess.run` kills only the tool (an
    orphaned z3 once grew to 15.5 GB; record 0067's tools run Silicon through here).  `kill_process_tree` reads the process
    table again until it finds nothing new.  A signal to the harness itself reaches the tools through `stop_everything`, which a
    script's `__main__` installs with `install_stop_handlers`: every script that starts a tool through this module does, or its tools
    survive a `timeout` or a Ctrl-C (they are in sessions of their own, where the signal does not reach).  What remains: a SIGKILL of
    the harness cannot be handled, so its tools are left until they end by themselves (the driver's own Silicon timeout), and a
    process that calls `setsid` itself and is orphaned is in no session or tree that the harness can find.
    The tool's own group and pid are killed whatever the process table shows, and every wait is bounded (`PS_TIMEOUT_S`, `KILL_WAIT_S`).
    The output goes to files, not pipes, so that a straggler holding the other end open cannot block the read."""
    with tempfile.TemporaryFile() as out, tempfile.TemporaryFile() as err:
        proc = start_tracked(cmd, stdout=out, stderr=err, stdin=subprocess.DEVNULL, env=env, cwd=cwd)
        try:
            try:
                proc.wait(timeout=timeout)
            except BaseException:
                kill_process_tree(proc.pid)
                reap_bounded(proc.wait)
                raise
            kill_process_tree(proc.pid, reaped=True)
        finally:
            untrack_group(proc.pid)
        out.seek(0)
        err.seek(0)
        stdout, stderr = out.read(), err.read()
    if text:
        return subprocess.CompletedProcess(cmd, proc.returncode, stdout.decode("utf-8", "replace"),
                                           stderr.decode("utf-8", "replace"))
    return subprocess.CompletedProcess(cmd, proc.returncode, stdout, stderr)


def run_tool(cmd: list[str], env: dict[str, str], timeout: int) -> ToolRun:
    """Run `cmd` from the repository root, keeping stdout and stderr apart; nothing it started outlives it
    (`run_in_group`)."""
    try:
        proc = run_in_group(cmd, env, timeout, cwd=ROOT)
    except subprocess.TimeoutExpired:
        return ToolRun(None, error=f"timed out after {timeout}s")
    except OSError as err:
        return ToolRun(None, error=f"could not be run ({cmd[0]}): {err}")
    return ToolRun(proc.returncode,
                   proc.stdout.decode("utf-8", "surrogateescape"),
                   proc.stderr.decode("utf-8", "surrogateescape"))


# Silicon starts one prover per hardware thread by default; on a big box that is dozens of Z3 processes whose startup alone costs about 30 s a run
# (M4.5e1d, owner question 286).  The harness and the driver (src/driver/silicon.cpp) pass the same cap: no outcome depends on it.
SILICON_PROVER_CAP = 16


# Record 0071 item 13 (Part T): a Viper file that declares a predicate (a user's `P_...`, a list predicate `PL_...`) is verified with Silicon's
# `--exhaleMode=2` (greedy first, then its more complete exhale, so two chunks of one predicate no longer fail a row that a third pointer could alias).
# The harness, `viper_mutate.py` and the driver (src/driver/silicon.cpp) key on the same thing: a line that starts with `predicate ` (at column 0; lines end at
# `\n` only).  It does not parse comments: a `//` line, an indented line or `predicates` does not count, but a line inside a `/* ... */` block comment that starts
# with `predicate ` does (known; the emitter writes no block comment, and the option on a file that needs none only runs a more complete exhale).
SILICON_EXHALE_MODE_OPTION = "--exhaleMode=2"
VPR_PREDICATE_PREFIX = "predicate "


def vpr_declares_predicate(path: Path) -> bool:
    """Whether the `.vpr` file at `path` has a line that starts with `predicate ` (lines end at `\n` only, as the driver's key splits them; no comment is parsed;
    an unreadable file declares none: Silicon reports it)."""
    try:
        with open(path, "r", encoding="utf-8", errors="surrogateescape", newline="\n") as f:
            return any(line.startswith(VPR_PREDICATE_PREFIX) for line in f)
    except OSError:
        return False


def silicon_exhale_args(path: Path) -> list[str]:
    """The argument that goes right after `--numberOfParallelVerifiers <n>` and before the file: `--exhaleMode=2` exactly when `path` declares a predicate."""
    return [SILICON_EXHALE_MODE_OPTION] if vpr_declares_predicate(path) else []


def silicon_command(path: Path, env: dict[str, str]) -> list[str]:
    """The command line of one Silicon run on a `.vpr` file: the number of parallel provers is the hardware thread count, at most `SILICON_PROVER_CAP`;
    `--exhaleMode=2` follows it when the file declares a predicate (record 0071 item 13), else the list is today's, byte for byte."""
    provers = min(os.cpu_count() or 1, SILICON_PROVER_CAP)
    return [env["CERASTES_JAVA"], "-Xss128m", "-jar", env["SILICON_JAR"],
            "--z3Exe", env["Z3_EXE"], "--numberOfErrorsToReport", "0",
            "--numberOfParallelVerifiers", str(provers), *silicon_exhale_args(path), str(path)]


def run_silicon(path: Path, exp: Expectation, env: dict[str, str], scale: int = 1) -> list[Outcome]:
    cmd = silicon_command(path, env)
    limit = SILICON_TIMEOUT_S * scale
    try:
        proc = run_in_group(cmd, env, limit, text=True)
    except subprocess.TimeoutExpired:
        return [Outcome(rel(path), [f"Silicon timed out after {limit}s"])]
    output = proc.stdout + proc.stderr
    result = parse_silicon_output(output, proc.returncode)
    problems = [result.problem] if result.problem else []
    if exp.kind == "verified":
        if not result.verified:
            problems.append("expected verified, but Silicon reported errors")
            problems += [f"  {e}" for e in result.errors]
    elif result.verified:
        problems.append("expected errors, but the program verified")
    else:
        problems += compare_errors(exp.errors, result.errors, path.name)
    return [Outcome(rel(path), problems, output)]


def run_label(mode: str, second_pass: str | None) -> str:
    """How a run is named: its mode, and in the second pass its library too."""
    return mode if second_pass is None else f"{mode}, {second_pass}"


def run_frontend(path: Path, exp: Expectation, env: dict[str, str], scale: int = 1,
                 second_pass: str | None = None) -> list[Outcome]:
    limit = FRONTEND_TIMEOUT_S * scale
    outcomes = []
    for mode in exp.modes:
        name = f"{rel(path)} [{run_label(mode, second_pass)}]"
        if exp.kind != "frontend-ok":
            outcomes.append(Outcome(name, [
                f"`expect: {exp.kind}` is not a front-end test (harness error)"]))
            continue
        cmd = [str(ROOT / "scripts" / "cpfe.sh"), MODE_OPTIONS[mode], *stdlib_args(mode, second_pass),
               "--no_code_gen", str(path)]
        try:
            proc = run_in_group(cmd, env, limit, text=True)
        except subprocess.TimeoutExpired:
            outcomes.append(Outcome(name, [f"cpfe timed out after {limit}s"]))
            continue
        output = proc.stdout + proc.stderr
        problems = []
        if proc.returncode != 0:
            problems.append(f"cpfe exited with status {proc.returncode}")
        if output.strip():
            problems.append("cpfe produced diagnostics")
        outcomes.append(Outcome(name, problems, output))
    return outcomes


def diag_command(path: Path, mode: str, library: str | None = None) -> list[str]:
    """The cerastes-fe command for a frontend-error/-warning test (from the root); `library` is the second pass's."""
    return [*FE_COMMAND, MODE_OPTIONS[mode], *stdlib_args(mode, library), *DIAG_OPTIONS, rel(path)]


def run_diags(path: Path, exp: Expectation, env: dict[str, str],
              opts: RunOptions) -> list[Outcome]:
    assert opts.registry is not None
    outcomes = []
    for mode in exp.modes:
        name = f"{rel(path)} [{run_label(mode, opts.second_pass)}]"
        if opts.update_golden:
            continue  # not a golden test: nothing to update
        run = run_tool(diag_command(path, mode, opts.second_pass), env, FRONTEND_TIMEOUT_S * opts.time_scale)
        outcomes.append(Outcome(name, evaluate_diags(run, exp, opts.registry, rel(path)),
                                run.stdout + run.stderr))
    return outcomes


def refused_command(path: Path, exp: Expectation) -> list[str]:
    """The cerastes-fe command for a frontend-refused test: its own options in
    place of a mode option (from the repository root)."""
    return [*FE_COMMAND, *exp.fe_options, rel(path)]


def run_refused(path: Path, exp: Expectation, env: dict[str, str],
                opts: RunOptions) -> list[Outcome]:
    if opts.update_golden:
        return []  # not a golden test: nothing to update
    run = run_tool(refused_command(path, exp), env, FRONTEND_TIMEOUT_S * opts.time_scale)
    return [Outcome(rel(path), evaluate_refused(run, exp), run.stdout + run.stderr)]


def walk_command(path: Path, mode: str, library: str | None = None) -> list[str]:
    """The cerastes-fe command for a golden test (run from the repo root); `library` is the second pass's."""
    return [*FE_COMMAND, MODE_OPTIONS[mode], *stdlib_args(mode, library), WALK_OPTION, rel(path)]


def run_golden(path: Path, exp: Expectation, env: dict[str, str],
               opts: RunOptions) -> list[Outcome]:
    outcomes = []
    modes = exp.all_modes or exp.modes
    for mode in exp.modes:
        name = f"{rel(path)} [{run_label(mode, opts.second_pass)}]"
        golden = golden_read_path(path, mode, modes, opts.library)
        run = run_tool(walk_command(path, mode, opts.second_pass), env, FRONTEND_TIMEOUT_S * opts.time_scale)
        actual = golden_text(run.stdout, run.stderr)
        if not opts.update_golden:
            expected = read_exact(golden) if golden.is_file() else None
            outcomes.append(Outcome(name, evaluate_golden(run, expected, rel(golden)),
                                    actual))
            continue
        # --update-golden: write what the front end printed, but never the
        # output of a failed or empty run.
        if problems := run_problems(run):
            outcomes.append(Outcome(name, ["not updated: " + p for p in problems], actual))
            continue
        golden = golden_write_path(path, mode, modes, opts.library, opts.second_pass is not None, actual)
        old = read_exact(golden) if golden.is_file() else None
        if old == actual:
            outcomes.append(Outcome(rel(golden), [], actual, label="UNCHANGED"))
            continue
        write_exact(golden, actual)
        notes = ([f"new golden file ({len(_split_lines(actual))} lines)"]
                 if old is None else compare_golden(old, actual, rel(golden)))
        outcomes.append(Outcome(rel(golden), [], actual, label="UPDATED", notes=notes))
    return outcomes


def run_verify(path: Path, exp: Expectation, env: dict[str, str],
               opts: RunOptions) -> list[Outcome]:
    """One `cerastes verify` run per mode of a `verified`, `error` or `rejected`
    test (see the module docstring and evaluate_verify)."""
    if opts.update_golden:
        return []  # not a golden test: nothing to update
    if path.resolve() in opts.unselected:
        return []  # left to the full check by the PR tier
    outcomes = []
    for mode in exp.modes:
        vpr = vpr_path(path, mode)
        # A file left by an earlier run cannot stand in for the one the driver
        # has to write now.
        for f in (vpr, vpr.with_name(vpr.name + ".map")):
            f.unlink(missing_ok=True)
        vpr.parent.mkdir(parents=True, exist_ok=True)
        cmd = verify_command(env, path, mode, vpr, [*exp.verify_options, *stdlib_args(mode, opts.second_pass)],
                             exp.timeout, opts.time_scale)
        started = time.monotonic()
        run = run_tool(cmd, env, verify_run_limit(exp, opts.time_scale))
        label = run_label(mode, opts.second_pass)
        opts.verify_times.append((time.monotonic() - started, rel(path), label))
        problems = evaluate_verify(run, exp, opts.registry, rel(path))
        if run.returncode in (VERIFY_OK, VERIFY_ERRORS) and vpr_expected(exp):
            problems += vpr_problems(vpr, rel(path),
                                     [rel(h) for h in helper_bodies_included(path)])
        outcomes.append(Outcome(f"{rel(path)} [{label}]", problems, run.stdout + run.stderr,
                                time_limit=time_limit_failure(run, exp, opts.registry, rel(path))))
    return outcomes


def run_one(path: Path, exp: Expectation | HeaderError, env: dict[str, str],
            opts: RunOptions) -> list[Outcome]:
    if isinstance(exp, HeaderError):
        return [Outcome(rel(path), [f"bad header: {exp}"])]
    if path.suffix == ".vpr":
        return [] if path.resolve() in opts.unselected else run_silicon(path, exp, env, opts.time_scale)
    if exp.kind == "golden":
        outcomes = run_golden(path, exp, env, opts)
    elif exp.kind == "frontend-diag":
        outcomes = run_diags(path, exp, env, opts)
    elif exp.kind == "frontend-refused":
        outcomes = run_refused(path, exp, env, opts)
    elif exp.kind in DRIVER_RUN_KINDS:
        outcomes = run_verify(path, exp, env, opts)
    else:
        # the library is named only in the second pass, so that outside it the call is as ever
        library = {} if opts.second_pass is None else {"second_pass": opts.second_pass}
        outcomes = run_frontend(path, exp, env, opts.time_scale, **library)
    if exp.native_ok and opts.native is not None and not opts.update_golden:
        outcomes += run_native(path, exp, env, opts.native, opts.second_pass)
    return outcomes


def rel(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(ROOT))
    except ValueError:
        return str(path)


# ---------------------------------------------------------------------------
# Test selection
# ---------------------------------------------------------------------------

@dataclasses.dataclass
class Selection:
    tests: list[Path] = dataclasses.field(default_factory=list)
    goldens: list[Path] = dataclasses.field(default_factory=list)  # under selected dirs
    skipped: dict[Path, str] = dataclasses.field(default_factory=dict)  # dir -> reason
    unrecognized: list[Path] = dataclasses.field(default_factory=list)  # source-like, not tests
    hidden: list[Path] = dataclasses.field(default_factory=list)  # tests inside skipped dirs
    helpers: list[Path] = dataclasses.field(default_factory=list)  # helper headers (headers/)
    # resolved tests under tests/long/ that a path of the command line named (a file, or a directory inside
    # tests/long/): they run without `--long` (decision 0057 item 3)
    named_long: set[Path] = dataclasses.field(default_factory=set)


UNRECOGNIZED_MESSAGE = ("looks like a C/C++/Viper source file, but its suffix is not a "
                        "test suffix (" + ", ".join(sorted(TEST_SUFFIXES)) + "), so it "
                        "would never run; rename it or remove it (a header that tests include "
                        "belongs in a `headers/` directory)")
# Helper headers (and `.inc`, `.def`, ... files that tests include) live only in a
# directory of this name, below the test area that uses them; they are never run
# as tests, hold no `expect:` line and must be included by some test.
HELPER_DIR_NAME = "headers"
_INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', re.MULTILINE)
HIDDEN_MESSAGE = ("has an `// expect:` header but is in a skipped directory, so it "
                  "would never run; move it out of the skipped directory or remove "
                  "the header")


def looks_like_source(name: str) -> bool:
    """A source-like file name that is not a test file name."""
    suffix = Path(name).suffix
    return suffix not in TEST_SUFFIXES and suffix.lower() in SOURCE_LIKE_SUFFIXES


def is_helper(path: Path, scan_root: Path) -> bool:
    """Whether a source-like file is in a `headers/` directory: a directory
    component of that name below the repository root (below the scanned
    directory, for a file outside the repository), so that where the repository
    is checked out cannot decide it."""
    try:
        parts = path.resolve().relative_to(ROOT.resolve()).parts
    except ValueError:
        try:
            parts = path.resolve().relative_to(scan_root.resolve()).parts
        except ValueError:
            return False
    return HELPER_DIR_NAME in parts[:-1]


def helper_area(path: Path) -> Path:
    """The directory that holds the `headers/` directory of a helper: the tests
    that may include it are below it."""
    parts = path.parts
    return Path(*parts[:max(i for i, p in enumerate(parts[:-1]) if p == HELPER_DIR_NAME)])


def active_source_text(text: str) -> str:
    """`text` without comments and without the lines of `#if 0` blocks (up to their
    `#else`, `#elif` or `#endif`), so that an include there is not an include.  Other
    conditionals count as active."""
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group().count("\n"), text, flags=re.S)
    out: list[str] = []
    skipping = 0  # nesting depth inside an `#if 0` block, 0 when not skipping
    for raw in text.split("\n"):
        line = re.sub(r"//.*$", "", raw)
        directive = re.match(r"^\s*#\s*(\w+)\s*(\S*)", line)
        word = directive.group(1) if directive else ""
        if skipping:
            if word in ("if", "ifdef", "ifndef"):
                skipping += 1
            elif word == "endif":
                skipping -= 1
            elif word in ("else", "elif") and skipping == 1:
                skipping = 0
            out.append("")
            continue
        if word == "if" and directive and directive.group(2) == "0":
            skipping = 1
            out.append("")
            continue
        out.append(line)
    return "\n".join(out)


def includes_of(path: Path) -> set[Path]:
    """The files that the `#include "..."` lines of `path` name, resolved against its
    directory (the harness passes no -I), which exist.  Includes in comments and in
    `#if 0` blocks do not count."""
    try:
        text = path.read_bytes().decode("utf-8", "replace")
    except OSError:
        return set()
    out = set()
    for name in _INCLUDE_RE.findall(active_source_text(text)):
        target = (path.parent / name).resolve()
        if target.is_file():
            out.add(target)
    return out


_TRANSPARENT_BLOCK_RE = re.compile(
    r'\s*(?:(?:\[\[.*?\]\]\s*)*(?:inline\s+)?namespace\b.*|extern\s*""\s*)\Z', re.DOTALL)
_NOT_A_BODY_RE = re.compile(r"\s*(?:struct|union|enum|class|namespace|typedef)\b")


def has_function_body(text: str) -> bool:
    """Whether `text` (a header) defines a function: a `{` at file scope, or in
    namespaces and `extern "C"` / `extern "C++"` blocks only (nested to any depth),
    whose statement so far has a `)` and is not a struct, union, enum, class,
    namespace or typedef, nor an initializer (`=` outside parentheses).  A
    function inside a class or any other braces is not a function of the file
    (the encoder rejects classes), and a block whose head is neither a namespace
    nor a linkage block hides what is inside it."""
    code = active_source_text(text)
    code = re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', '""', code)
    stack: list[bool] = []  # one entry per open brace: is it a namespace or linkage block
    start = 0  # where the statement at the current (transparent) level began
    for i, ch in enumerate(code):
        at_top = all(stack)
        if ch == "{":
            if at_top:
                stmt = code[start:i]
                if _TRANSPARENT_BLOCK_RE.match(stmt):
                    stack.append(True)
                    start = i + 1
                    continue
                paren, flat = 0, []
                for c in stmt:
                    paren += (c == "(") - (c == ")")
                    flat.append(c if paren == 0 else " ")
                outer = "".join(flat)
                if (")" in stmt and "=" not in outer.replace("==", "")
                        and not _NOT_A_BODY_RE.match(stmt)):
                    return True
            stack.append(False)
        elif ch == "}":
            if stack:
                stack.pop()
            if all(stack):
                start = i + 1
        elif ch == ";" and at_top:
            start = i + 1
    return False


def in_headers_dir(path: Path, base: Path) -> bool:
    """Whether `path` is in a `headers/` directory: below the repository root, else
    below `base` (a test outside the repository, in the self-test)."""
    for root in (ROOT, base):
        try:
            return HELPER_DIR_NAME in path.resolve().relative_to(root.resolve()).parts[:-1]
        except ValueError:
            continue
    return False


def helpers_included(test: Path) -> list[Path]:
    """The helper headers that `test` includes, directly or through other helpers
    (comments and `#if 0` aside), resolved."""
    out: list[Path] = []
    seen: set[Path] = set()
    todo = [test.resolve()]
    while todo:
        f = todo.pop()
        for g in sorted(includes_of(f)):
            if g in seen or not in_headers_dir(g, test.parent):
                continue
            seen.add(g)
            todo.append(g)
            out.append(g)
    return out


def helper_bodies_included(test: Path) -> list[Path]:
    """The helper headers with a function body that `test` includes, directly or
    through other helpers (comments and `#if 0` aside): the files whose bodies the
    driver must verify with the test."""
    out: list[Path] = []
    for g in helpers_included(test):
        try:
            if has_function_body(g.read_bytes().decode("utf-8", "replace")):
                out.append(g)
        except OSError:
            pass
    return out


# ---------------------------------------------------------------------------
# The PR tier (decision 0016 item 14)
# ---------------------------------------------------------------------------

def reaches_silicon(path: Path, exp: Expectation | HeaderError) -> bool:
    """Whether a run of the test reaches Silicon: a `.vpr` test, or a `verified` or
    `error` test (a `rejected` one stops in the front end)."""
    return isinstance(exp, Expectation) and (
        path.suffix == ".vpr" or (is_verify_test(path, exp) and vpr_expected(exp)))


def silicon_runs(path: Path, exp: Expectation) -> int:
    """The Silicon runs of a test that reaches Silicon: one per mode, one for a `.vpr` test."""
    return 1 if path.suffix == ".vpr" else len(exp.modes)


def in_pr_sample(test: Path) -> bool:
    """Whether `test` is in the PR tier's fixed sample: 1 in PR_SAMPLE by a hash of its
    path relative to the repository root, so that adding a file moves no other in or out."""
    digest = hashlib.sha256(Path(rel(test)).as_posix().encode()).hexdigest()
    return int(digest, 16) % PR_SAMPLE == 0


@dataclasses.dataclass
class PrTier:
    base: str  # the merge base, a full commit name
    changed: set[Path]  # resolved files changed since `base`, the working tree included

    def selects(self, test: Path) -> bool:
        """Whether the PR tier makes the Silicon runs of `test`.  Never for a long-running test, changed or
        sampled (decision 0057 item 3): the tier is the fast one."""
        if is_long(test):
            return False
        return (test.resolve() in self.changed or _under(test, DOC_EXAMPLES) or in_pr_sample(test)
                or any(h in self.changed for h in helpers_included(test)))


def pr_tier(ref: str) -> PrTier:
    """The PR tier against `ref`: the files that differ between `git merge-base <ref>
    HEAD` and the working tree, and the untracked ones (a new test not yet committed
    is a changed test).  A ref git cannot resolve is a UsageError."""
    def git(*args: str) -> str:
        proc = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)
        if proc.returncode != 0:
            raise UsageError(f"--pr-base {ref}: `git {' '.join(args)}` failed"
                             + (f": {proc.stderr.strip()}" if proc.stderr.strip() else ""))
        return proc.stdout
    base = git("merge-base", ref, "HEAD").strip()
    names = (git("diff", "--name-only", "--no-renames", "-z", base, "--").split("\0")
             + git("ls-files", "--others", "--exclude-standard", "-z").split("\0"))
    return PrTier(base, {(ROOT / n).resolve() for n in names if n})


def helper_problems(helpers: list[Path]) -> list[tuple[Path, str]]:
    """Problems with the helper headers: one that has an `// expect:` line is a
    test in disguise, and one that no test includes (directly, or through other
    helpers) is an orphan that nothing verifies.  Looks at the whole tree of the
    helper's area, whatever was selected."""
    problems: list[tuple[Path, str]] = []
    reach: dict[Path, set[Path]] = {}
    for h in helpers:
        if has_expect_header(h):
            problems.append((h, "a helper header is not a test: it must not have an "
                                "`// expect:` line"))
        area = helper_area(h.resolve())
        if area not in reach:
            tests, files = [], []
            for f in sorted(area.rglob("*")):
                if f.is_file() and f.suffix in (".c", ".cpp"):
                    tests.append(f)
                elif f.is_file() and looks_like_source(f.name):
                    files.append(f)
            graph = {f.resolve(): includes_of(f) for f in tests + files}
            seen: set[Path] = set()
            todo = [t.resolve() for t in tests]
            while todo:
                f = todo.pop()
                for g in graph.get(f, includes_of(f)):
                    if g not in seen:
                        seen.add(g)
                        todo.append(g)
            reach[area] = seen
        if h.resolve() not in reach[area]:
            problems.append((h, "orphan helper header: no test includes it (directly or through "
                                "another helper), so nothing verifies it; include it from a "
                                "test or remove it"))
    return problems


def has_expect_header(path: Path) -> bool:
    """Whether the leading comment block of `path` has an `// expect:` line."""
    try:
        text = path.read_bytes().decode("utf-8", "replace")
    except OSError:
        return False
    for raw in text.splitlines():
        line = raw.strip()
        if line and not line.startswith("//"):
            return False
        if _EXPECT_RE.match(line):
            return True
    return False


def skip_reason(directory: Path) -> str | None:
    """The reason in `directory`'s skip marker, or None if it has none."""
    marker = directory / SKIP_MARKER
    if not marker.is_file():
        return None
    allowed = {(ROOT / a).resolve() for a in SKIP_ALLOWED}
    if directory.resolve() not in allowed:
        raise UsageError(
            f"{rel(marker)}: a skip marker is not permitted here; only "
            + ", ".join(sorted(str(a) for a in SKIP_ALLOWED))
            + " may have one (SKIP_ALLOWED in scripts/run_tests.py)")
    reason = marker.read_text().strip()
    if not reason:
        raise UsageError(f"{rel(marker)} is empty; write in it why the directory "
                         "is skipped")
    if "\n" in reason:
        raise UsageError(f"{rel(marker)}: the reason must be a single line")
    return reason


def skipping_directory(path: Path) -> Path | None:
    """The nearest directory at or above `path` that has a skip marker.

    The search stops at the repository root for paths inside it.
    """
    start = path.resolve()
    if not start.is_dir():
        start = start.parent
    for directory in (start, *start.parents):
        if skip_reason(directory) is not None:
            return directory
        if directory == ROOT:
            break
    return None


def default_paths() -> list[str]:
    """DEFAULT_PATHS under the repository root; one that is missing is an error.

    A missing default (a deleted examples directory, say) must not shrink the
    run quietly, so it is a usage error naming the path.
    """
    paths = []
    for p in DEFAULT_PATHS:
        full = ROOT / p
        if not full.is_dir():
            raise UsageError(f"default test directory {p} is missing (looked for "
                             f"{full}); restore it, or name the tests to run")
        paths.append(str(full))
    return paths


def discover(paths: list[str]) -> Selection:
    """The tests and golden files under `paths`, minus skipped directories."""
    sel = Selection()
    seen: set[Path] = set()
    seen_goldens: set[Path] = set()

    def skip(directory: Path) -> None:
        reason = skip_reason(directory)
        assert reason is not None
        if directory.resolve() in sel.skipped:
            return
        sel.skipped[directory.resolve()] = reason
        # Real tests hidden in a skipped directory would never run.
        for dirpath, _dirs, filenames in os.walk(directory):
            for name in sorted(filenames):
                f = Path(dirpath) / name
                if (f.suffix in TEST_SUFFIXES or looks_like_source(name)) \
                        and has_expect_header(f):
                    sel.hidden.append(f)

    def add_test(f: Path) -> None:
        if f.resolve() not in seen:
            seen.add(f.resolve())
            sel.tests.append(f)

    for p in map(Path, paths):
        if not p.exists():
            raise UsageError(f"not a test file or directory: {p}")
        if (blocker := skipping_directory(p)) is not None:
            skip(blocker)
            continue
        if p.is_file():
            if p.suffix not in TEST_SUFFIXES:
                raise UsageError(f"not a test file or directory: {p}")
            add_test(p)
            if is_long(p):
                sel.named_long.add(p.resolve())
            continue
        tests: list[Path] = []
        goldens: list[Path] = []
        unrecognized: list[Path] = []
        helpers: list[Path] = []
        for dirpath, dirnames, filenames in os.walk(p):
            directory = Path(dirpath)
            if skip_reason(directory) is not None:
                skip(directory)
                dirnames[:] = []
                continue
            for name in filenames:
                f = directory / name
                if f.suffix in TEST_SUFFIXES:
                    tests.append(f)
                elif name.endswith(GOLDEN_SUFFIX):
                    goldens.append(f)
                elif looks_like_source(name):
                    (helpers if is_helper(f, p) else unrecognized).append(f)
        for f in sorted(tests):
            add_test(f)
            if is_long(p) and is_long(f):
                sel.named_long.add(f.resolve())
        sel.helpers += [f for f in sorted(helpers) if f not in sel.helpers]
        sel.unrecognized += [f for f in sorted(unrecognized) if f not in sel.unrecognized]
        for g in sorted(goldens):
            if g.resolve() not in seen_goldens:
                seen_goldens.add(g.resolve())
                sel.goldens.append(g)
    return sel


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def required_env(headers: dict[Path, Expectation | HeaderError]) -> list[str]:
    """The environment variables the selected tests need."""
    names: list[str] = []
    for path, exp in headers.items():
        if not isinstance(exp, Expectation):
            continue
        if path.suffix == ".vpr":
            names += ["CERASTES_JAVA", "SILICON_JAR", "Z3_EXE"]
        elif exp.kind in DRIVER_RUN_KINDS:
            names += ["CERASTES_VERIFY"]
            if tied_library(exp) is not None:
                names += [STDLIB_TABLE_VARIABLE]
            if exp.kind == "rejected" or exp.diags:
                names += ["CERASTES_EDG_GEN"]  # the tags of the expected diagnostics
        elif exp.kind == "frontend-ok":
            names += ["CPFE", "EDG_CLANG_VER_SCRAPE"]
        elif exp.kind == "golden":
            names += ["CERASTES_FE", "EDG_CLANG_VER_SCRAPE"]
        elif exp.kind == "frontend-diag":
            names += ["CERASTES_FE", "EDG_CLANG_VER_SCRAPE", "CERASTES_EDG_GEN"]
        elif exp.kind == "frontend-refused":
            names += ["CERASTES_FE", "EDG_CLANG_VER_SCRAPE"]
    return list(dict.fromkeys(names))


def needs_edg_tools(headers: dict[Path, Expectation | HeaderError]) -> bool:
    """Whether a selected test runs a tool built from the EDG tree."""
    return any(isinstance(e, Expectation)
               and (e.kind in ("frontend-ok", "golden", "frontend-diag", "frontend-refused")
                    or is_verify_test(f, e))  # `cerastes verify` is built from the EDG tree
               for f, e in headers.items())


def print_outcome(o: Outcome, verbose: bool) -> None:
    label = o.label or ("FAIL" if o.problems else "PASS")
    # PASS/FAIL/SKIP lines line up; UPDATED/UNCHANGED take one space.
    print(f"{label}{'  ' if len(label) == 4 else ' '}{o.name}")
    lines = o.problems + o.notes
    shown = lines if verbose else lines[:MAX_PROBLEM_LINES]
    for p in shown:
        print(f"      {printable(p)}")
    if len(shown) < len(lines):
        print(f"      ... {len(lines) - len(shown)} more lines (-v shows them all)")
    if o.problems and verbose and o.output:
        print("      --- output ---")
        print("\n".join("      " + printable(l) for l in o.output.splitlines()))


def print_slowest_runs(times: list[tuple[float, str, str]]) -> None:
    """The SLOWEST_RUNS_SHOWN slowest `cerastes verify` runs (all of them if fewer ran), slowest first: the numbers
    to tune CERASTES_TIME_SCALE with.  Equal times are in the order of the test and mode."""
    print(f"\nslowest cerastes verify runs (wall seconds, at most {SLOWEST_RUNS_SHOWN}):")
    for seconds, name, mode in sorted(times, key=lambda t: (-t[0], t[1], t[2]))[:SLOWEST_RUNS_SHOWN]:
        print(f"      {seconds:8.1f}  {printable(name)} [{mode}]")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("paths", nargs="*",
                        help="test files or directories (default: "
                             + " and ".join(f"{p}/" for p in DEFAULT_PATHS)
                             + "; a missing default directory is an error)")
    parser.add_argument("-j", "--jobs", type=int, default=None,
                        help=f"parallel tests (default: ${JOBS_VARIABLE} from the shell if set, "
                             "else half the CPUs; an explicit -j wins)")
    parser.add_argument("-v", "--verbose", action="store_true",
                        help="print full diffs and tool output for failing tests")
    parser.add_argument("--check-headers", action="store_true",
                        help="only validate expectation headers and look for "
                             "orphan golden files")
    parser.add_argument("--count-error-twins", action="store_true",
                        help="print the number of positive tests of tests/scalar that have a "
                             "twin expecting an `error` (the acceptance count) and exit")
    parser.add_argument("--expect-passed", type=int, metavar="N",
                        help="fail unless exactly N tests passed and none failed: for a "
                             "directory whose size a generator states (check.sh pins the "
                             "VIR self-test's case count with it); with --pr-base, the "
                             "Silicon runs left to the full check count as passed")
    parser.add_argument("--update-golden", action="store_true",
                        help="write the golden files of the selected golden tests "
                             "instead of comparing (review the diff; never in "
                             "check.sh)")
    parser.add_argument("--long", action="store_true",
                        help=f"also run the long-running tests under {LONG_DIR}/ (decision 0057): without it a "
                             "run skips them and counts them in the summary; a path inside "
                             f"{LONG_DIR}/ named on the command line is run either way (check.sh passes it "
                             "when CERASTES_LONG=1; not with --pr-base, which never selects a long test)")
    parser.add_argument("--time-limit-report", metavar="FILE",
                        help="write FILE, a file under build/, with the runs that failed only at the driver's Silicon time limit, and exit "
                             f"{TIME_LIMIT_STATUS} when every failed run is one (check.sh's "
                             "CERASTES_CHECK_KEEP_GOING=1, decision 0016)")
    parser.add_argument("--vpr-dir", metavar="DIR",
                        help="keep the Viper in DIR, a directory named `vpr` under build/ and not build/vpr or "
                             "below it, instead of build/vpr")
    parser.add_argument("--stdlib", metavar="LIBRARY",
                        help=f"the second pass (record 0083 item 9), `{PASS_LIBRARY}` only: run again the C++ tests that "
                             "include a C++ library header, with `--stdlib=` on every C++ command; tied tests never run "
                             "in it, and its Viper goes to build/libc++/vpr")
    parser.add_argument("--pr-base", metavar="REF", default="",
                        help="the PR tier of CI (decision 0016 item 14): Silicon runs only for the "
                             "tests changed since `git merge-base REF HEAD`, the doc examples and a "
                             f"fixed 1-in-{PR_SAMPLE} sample, every other run as usual; an empty REF "
                             "(check.sh's default) runs everything")
    args = parser.parse_args(argv)
    global VPR_DIR
    report = None
    if args.time_limit_report is not None:
        try:
            report = time_limit_report_path(args.time_limit_report)  # refused before anything is removed
            report.unlink(missing_ok=True)  # first of all: a report of an earlier run is never read as this one's
        except UsageError as err:
            print(f"run_tests.py: {err}", file=sys.stderr)
            return 2
        except OSError as err:
            print(f"run_tests.py: --time-limit-report {args.time_limit_report}: {err}", file=sys.stderr)
            return 2
    if args.stdlib is not None and args.stdlib != PASS_LIBRARY:
        print(f"run_tests.py: --stdlib={args.stdlib}: the second pass is --stdlib={PASS_LIBRARY} (record 0083 item 9); a test "
              "of another library is tied to it by `// verify-options:`", file=sys.stderr)
        return 2
    if args.stdlib is not None:
        VPR_DIR = PASS_VPR_DIR  # an explicit --vpr-dir, below, wins
    if args.vpr_dir is not None:
        try:
            VPR_DIR = alone_vpr_dir(args.vpr_dir)
        except UsageError as err:
            print(f"run_tests.py: {err}", file=sys.stderr)
            return 2
    try:
        scale = time_scale()  # read once; an invalid value is refused in every mode, also those that run no tool
    except UsageError as err:
        print(f"run_tests.py: {err}", file=sys.stderr)
        return 2
    if args.count_error_twins:
        print(count_error_twins())
        return 0
    if args.long and args.pr_base:
        # the PR tier never selects a long test (decision 0057 item 3): `--long` would promise a run that
        # the tier cannot make, so the pair is refused rather than one of them quietly winning
        print("run_tests.py: --long cannot be combined with --pr-base: the PR tier never selects a "
              "long-running test (decision 0057)", file=sys.stderr)
        return 2
    if scale is not None and not args.check_headers:
        print(f"time scale {scale} ({TIME_SCALE_VARIABLE}): every time limit of this run is multiplied by {scale}")

    try:
        sel = discover(args.paths or default_paths())
    except UsageError as err:
        print(f"run_tests.py: {err}", file=sys.stderr)
        return 2
    for directory, reason in sel.skipped.items():
        print(f"SKIP  {rel(directory)}: {reason}")
    if not (sel.tests or sel.goldens or sel.unrecognized or sel.hidden or sel.helpers):
        skipped = f" ({len(sel.skipped)} directories skipped)" if sel.skipped else ""
        print(f"run_tests.py: no tests found{skipped}", file=sys.stderr)
        return 2

    headers = {f: read_header(f) for f in sel.tests}
    orphans = find_orphan_goldens(sel.goldens, headers)
    env = load_env()
    try:
        check_diag_headers(headers, env)
    except UsageError as err:
        print(f"run_tests.py: {err}", file=sys.stderr)
        return 2

    # the twin rule looks at the whole tree of each area that a selected test is in
    cross = cross_file_problems([(area, neg) for area, neg in TWIN_AREAS
                                 if any(under_area(f, area) for f in headers)])
    helper_probs = helper_problems(sel.helpers)
    note_probs = internal_note_problems(headers)

    if args.check_headers:
        bad = 0
        for f, exp in headers.items():
            if isinstance(exp, HeaderError):
                bad += 1
                print(f"{rel(f)}: bad header: {exp}")
        for f, message in cross:
            print(f"{rel(f)}: bad header: {message}")
        for f, message in helper_probs:
            print(f"{rel(f)}: {message}")
        for f, message in note_probs:
            print(f"{rel(f)}: {message}")
        for g in orphans:
            print(f"{rel(g)}: {ORPHAN_MESSAGE}")
        for f in sel.unrecognized:
            print(f"{rel(f)}: {UNRECOGNIZED_MESSAGE}")
        for f in sel.hidden:
            print(f"{rel(f)}: {HIDDEN_MESSAGE}")
        summary = (f"{len(headers) - bad} of {len(headers)} headers ok, "
                   f"{len(orphans)} orphan golden files, {len(sel.skipped)} skipped")
        if cross:
            summary += f", {len(cross)} positive tests without a must-fail twin"
        if helper_probs:
            summary += f", {len(helper_probs)} problems with helper headers"
        if note_probs:
            summary += f", {len(note_probs)} problems with internal-note lines"
        if sel.unrecognized:
            summary += f", {len(sel.unrecognized)} files with an unrecognized suffix"
        if sel.hidden:
            summary += f", {len(sel.hidden)} tests hidden in skipped directories"
        print(summary)
        return 1 if bad or cross or helper_probs or note_probs or orphans or sel.unrecognized \
            or sel.hidden else 0

    if args.jobs is None:  # an explicit -j wins: the variable is consulted only here
        try:
            args.jobs = default_jobs()
        except UsageError as err:
            print(f"run_tests.py: {err}", file=sys.stderr)
            return 2

    # decision 0057 item 3: a long-running test is skipped unless `--long` or a path inside tests/long/
    # named it, and counted.  Only a test whose header is good is skipped: a bad header fails every run
    # (item 4), and a skipped test leaves the run entirely (no tools required, no Viper expected of it).
    # (a named path is run, except under the PR tier, which never selects a long test: counted as skipped)
    long_skipped = [f for f in sel.tests if isinstance(headers[f], Expectation) and is_long(f)
                    and not args.long and (f.resolve() not in sel.named_long or bool(args.pr_base))]
    for f in long_skipped:
        print(f"SKIP  {rel(f)}: long-running test (`--long`, CERASTES_LONG=1 for check.sh, or naming it "
              "runs it; decision 0057)")
        del headers[f]
    sel.tests = [f for f in sel.tests if f in headers]

    try:
        require(env, *required_env(headers), *([STDLIB_TABLE_VARIABLE] if args.stdlib else []))
        if args.stdlib and args.stdlib not in installed_libraries(env):
            raise UsageError(f"--stdlib={args.stdlib}: {STDLIB_TABLE_VARIABLE} names no {args.stdlib} on this host "
                             f"({' '.join(installed_libraries(env))})")
        if needs_edg_tools(headers) and (
                (problem := edg_tree_problem()) is not None
                or (problem := edg_stamp_problem()) is not None):
            raise UsageError(problem)
    except UsageError as err:
        print(f"run_tests.py: {err}", file=sys.stderr)
        return 2

    # decision 0031: a test of another platform's system headers is skipped here, by name
    elsewhere = [f for f in sel.tests if isinstance(headers[f], Expectation)
                 and headers[f].platform not in (None, HOST_PLATFORM)]
    for f in elsewhere:
        print(f"SKIP  {rel(f)}: runs on {headers[f].platform} only (decision 0031)")
        del headers[f]
    sel.tests = [f for f in sel.tests if f in headers]

    # record 0083 item 9: a test tied to a library that the host does not have, and in the second pass every tied test, is
    # skipped here, by name
    tied = [(f, tied_library(headers[f]) if args.stdlib else unavailable_library(headers[f], env))
            for f in sel.tests if isinstance(headers[f], Expectation)]
    tied = [(f, library) for f, library in tied if library is not None]
    for f, library in tied:
        why = (f"tied to {tie_name(headers[f])}, a tied test never runs in the second pass (record 0083 item 9)"
               if args.stdlib else library_skip_reason(library, env, tie_name(headers[f])))
        print(f"SKIP  {rel(f)}: {why}")
        del headers[f]
    sel.tests = [f for f in sel.tests if f in headers]

    # the second pass runs the C++ runs of the tests that include a C++ library header, and nothing else
    if args.stdlib:
        outside = [f for f in sel.tests if isinstance(headers[f], Expectation) and not in_second_pass(f, headers[f])]
        for f in outside:
            del headers[f]
        for f, exp in headers.items():
            if isinstance(exp, Expectation):
                headers[f] = dataclasses.replace(exp, modes=["c++20"], all_modes=exp.modes)
        sel.tests = [f for f in sel.tests if f in headers]
        print(f"second pass ({STDLIB_OPTION}{args.stdlib}): {len(sel.tests)} tests; {len(outside)} others have no C++ run "
              "with a C++ library header and are not part of it")
        if not (sel.tests or orphans or cross or helper_probs or note_probs or sel.unrecognized or sel.hidden):
            print(f"run_tests.py: the second pass ({STDLIB_OPTION}{args.stdlib}) selects no test", file=sys.stderr)
            return 2

    try:
        profile, exclusions = profile_exclusions()
    except UsageError as err:
        print(f"run_tests.py: {err}", file=sys.stderr)
        return 2
    if args.stdlib and exclusions:
        # an exclusion records a divergence of the default run; applied here it would turn any failure of the pass into a pass
        print(f"profile {profile}: its exclusions are not applied in the second pass")
        exclusions = []
    elif exclusions:
        print(f"profile {profile}: {len(exclusions)} exclusions (decision 0053 item 7)")

    opts = RunOptions(verbose=args.verbose, update_golden=args.update_golden, time_scale=scale or 1,
                      second_pass=args.stdlib, library=args.stdlib or default_family(env))
    left = 0  # the Silicon runs the PR tier leaves to the full check
    if args.pr_base:
        try:
            tier = pr_tier(args.pr_base)
        except UsageError as err:
            print(f"run_tests.py: {err}", file=sys.stderr)
            return 2
        silicon = [f for f, e in headers.items() if reaches_silicon(f, e)]
        opts.unselected = frozenset(f.resolve() for f in silicon if not tier.selects(f))
        left = sum(silicon_runs(f, headers[f]) for f in silicon if f.resolve() in opts.unselected)
        print(f"PR tier: merge base {tier.base[:12]}, {len(tier.changed)} files changed; "
              f"Silicon runs for {len(silicon) - len(opts.unselected)} of {len(silicon)} tests")
    outcomes: list[Outcome] = []
    verify_tests = [(f, e) for f, e in headers.items()
                    if isinstance(e, Expectation) and is_verify_test(f, e)
                    and f.resolve() not in opts.unselected]
    # A run that must produce Viper starts from an empty build/vpr/ with its
    # MANIFEST, so scripts/lint_viper.py can require every file of this run.
    if not args.update_golden and any(vpr_expected(e) for _, e in verify_tests):
        try:
            manifest = vpr_manifest(verify_tests)
            run_id = make_run_id(manifest)
            lock_vpr_dir()
            reset_vpr_dir(manifest, run_id)
            shown = "build/vpr" if args.vpr_dir is None and args.stdlib is None else rel(VPR_DIR)
            print(f"{shown}: run {run_id}, {len(manifest)} files expected")
        except UsageError as err:
            print(f"run_tests.py: {err}", file=sys.stderr)
            return 2
    native_tests = [(f, e) for f, e in headers.items()
                    if isinstance(e, Expectation) and e.native_ok]
    try:
        if any(isinstance(e, Expectation) and e.diags for e in headers.values()):
            opts.registry = load_registry(env)
        if native_tests and not args.update_golden:
            opts.native, canaries = prepare_native(env, native_tests, opts.time_scale, args.stdlib)
            if opts.native.note:
                print(opts.native.note)
            for o in canaries:
                outcomes.append(o)
                print_outcome(o, args.verbose)
    except UsageError as err:
        print(f"run_tests.py: {err}", file=sys.stderr)
        return 2
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for result in pool.map(lambda f: apply_exclusions(f, run_one(f, headers[f], env, opts), exclusions,
                                                          profile), sel.tests):
            for o in result:
                outcomes.append(o)
                print_outcome(o, args.verbose)
    for g in orphans:
        o = Outcome(rel(g), [ORPHAN_MESSAGE])
        outcomes.append(o)
        print_outcome(o, args.verbose)
    for f, message in cross + helper_probs + note_probs:
        o = Outcome(rel(f), [message])
        outcomes.append(o)
        print_outcome(o, args.verbose)
    for files, message in ((sel.unrecognized, UNRECOGNIZED_MESSAGE), (sel.hidden, HIDDEN_MESSAGE)):
        for f in files:
            o = Outcome(rel(f), [message])
            outcomes.append(o)
            print_outcome(o, args.verbose)

    failed = sum(1 for o in outcomes if o.problems)
    updated = sum(1 for o in outcomes if not o.problems and o.label == "UPDATED")
    unchanged = sum(1 for o in outcomes if not o.problems and o.label == "UNCHANGED")
    passed = len(outcomes) - failed - updated - unchanged
    summary = f"{passed} passed, {failed} failed, {len(sel.skipped) + len(elsewhere) + len(tied)} skipped"
    if long_skipped:
        summary += f", {len(long_skipped)} long skipped"
    if exclusions:
        diverging = sum(1 for o in outcomes if o.label == DIVERGES)
        summary += f", {diverging} diverging as the profile {profile} records"
    if opts.native is not None:
        summary += ", native-ok runs: " + ", ".join(
            f"{c.family} {opts.native.runs.get(c.family, 0)}" for c in opts.native.compilers)
    if args.update_golden:
        summary += f", {updated} goldens updated, {unchanged} unchanged"
    if args.pr_base:
        summary += f", {left} Silicon runs left to the full check (PR tier)"
    if args.stdlib:  # the last line says which run it was
        summary += f", second pass with {args.stdlib}"
    if scale is not None:  # a green run with longer limits says so where it is quoted: its last line
        summary += f", time scale {scale}"
    if scale is not None and opts.verify_times:
        print_slowest_runs(opts.verify_times)
    print(f"\n{summary}")
    lost = [o.name for o in outcomes if o.problems and o.time_limit]
    if report is not None:
        write_time_limit_report(report, lost)
    if args.expect_passed is not None and not failed and passed + left != args.expect_passed:
        print(f"run_tests.py: expected exactly {args.expect_passed} passing tests, "
              f"got {passed}" + (f" and {left} left to the full check" if args.pr_base else ""),
              file=sys.stderr)
        return 1
    # TIME_LIMIT_STATUS only when every failed run is a time limit; with --expect-passed a failed run already
    # misses the count, so that such a run is an ordinary failure
    if failed and report is not None and args.expect_passed is None and len(lost) == failed:
        return TIME_LIMIT_STATUS
    return 1 if failed else 0


if __name__ == "__main__":
    install_stop_handlers()
    sys.exit(main())
