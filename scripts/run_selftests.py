#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The harness self-tests of scripts/check.sh, at once (decision 0016 item 16).

  run_selftests.py [--jobs N]    every suite of SUITES, its tests cut into units that run in a pool of N processes
                                 (else CERASTES_JOBS, else run_tests.py's default); exit 0 only when every test of
                                 every suite ran exactly once and passed
  run_selftests.py --serial      the suites as they ran before: one `python3 scripts/<suite>.py` each, in order,
                                 stopping at the first that fails

There is no way to run a part of them: a filter would let the check pass with a test that did not run.

A UNIT is one unittest.TestCase class, or, for a class named in SPLIT, one of its N shares (every Nth test by index;
each share pays the class's setUpClass).  Each unit is a process of its own, with the caller's environment, but for
CERASTES_JOBS: a unit of the pool gets 1, so that a test that starts provers or run_tests.py does not take the whole job
count again.  The classes named in ALONE measure time or write a fixed path under build/ or the tree: they run one at a
time, after the pool is empty, with the caller's environment as it is.

What keeps a test from being lost, each a red run that names what is wrong:
  - SUITES is exactly the scripts/test_*.py files on disk;
  - every suite is listed by unittest's own loader (load_tests and generated classes are seen) in a process of its own;
    a suite that cannot be imported, or lists no test, or lists an id twice, is red, and so is one whose import gives
    another file than <suite>.py (a package of the same name is imported before the file);
  - a name in SPLIT or ALONE that matches no class of its suite is red;
  - a unit writes its tally to a file of its own, never to stdout: the ids it ran, each id's outcome and unittest's
    counts.  A unit that dies, exits without a tally, exits against its own tally, or ran another set of ids than it
    was given, is red;
  - per suite, the ids that ran are exactly the ids listed, each once, compared as sets and by count.

The output is one line per unit in a fixed order (the pool's units in table order, then the ALONE ones), a failing
unit's whole output after its line, and one line per suite in table order at the end.
"""

from __future__ import annotations

import collections
import concurrent.futures
import dataclasses
import importlib
import json
import os
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent

# The suites, in the order check.sh had them.
SUITES = (
    "test_run_tests",
    "test_walker_oracle",
    "test_lint_viper",
    "test_viper_tokens",
    "test_lint_mutate",
    "test_lintcmp",
    "test_viper_mutate",
    "test_mutate",
    "test_vlibc_contracts",
    "test_object_identity",
    "test_check_paths",
    "test_check_parts",
    "test_run_contracts",
    "test_ci_rerun",
    "test_run_selftests",
    "test_shim_fingerprint",
    "test_stdlib_macros",
    "test_stdlib_values",
    "test_compiler_option",
    "test_build_check",
)

# (suite, class) -> N: the class is cut into N units, so that no one class sets the length of the whole run.  These are the
# classes that took over two minutes as one unit (M4.7 session 6, a loaded workstation).
SPLIT: dict[tuple[str, str], int] = {
    ("test_run_tests", "DocBuildWarningsTests"): 3,
    ("test_run_tests", "EdgTreeToolTests"): 2,
    ("test_run_tests", "EndToEndTests"): 3,
    ("test_run_tests", "EvaluatedOtherwiseLiveTests"): 3,
    ("test_run_tests", "LibraryFixtureTests"): 4,
    ("test_run_tests", "NativeCanaryTests"): 2,
    ("test_run_tests", "NativeRunTests"): 2,
    ("test_run_tests", "PrTierTests"): 2,
    ("test_run_tests", "RealDriverTests"): 4,
    ("test_lint_viper", "FnptrElementTests"): 2,
    ("test_lint_viper", "PartCStructAmountTests"): 3,
    ("test_lint_viper", "StringAtomTests"): 3,
    ("test_lint_mutate", "CellClassTests"): 4,
    ("test_lint_mutate", "ElemClassTests"): 4,
    ("test_lint_mutate", "FnptrClassTests"): 3,
    ("test_lint_mutate", "PlaceClassTests"): 2,
}

# (suite, class) -> why it runs alone.
ALONE: dict[tuple[str, str], str] = {
    ("test_run_tests", "BootstrapGitEnvironmentTests"):
        "runs the real `bootstrap.sh --build-only`: rewrites build/env.sh and may relink the binaries under build/",
    ("test_run_tests", "HermeticEnvironmentTests"): "runs BootstrapGitEnvironmentTests again, in a poisoned shell",
    ("test_run_tests", "TreeScriptTwinTests"): "runs bootstrap.sh, which writes build/toolchain.env before it refuses",
    ("test_run_tests", "NothingLeftBehindTests"): "bounds a tool's kill in seconds (BOUND_S 3.5 at a 1 s timeout)",
    ("test_run_tests", "VprLockTests"): "a second run must be refused within 5 s",
    ("test_viper_tokens", "FormTests"): "a 0.5 s limit on the token tool",
    ("test_mutate", "RunTests"): "a 1 s verifier limit that the runs that do not sleep must meet",
    ("test_mutate", "ProgressTests"): "waits for progress lines against a deadline",
}


@dataclasses.dataclass(frozen=True)
class Table:
    """What a run covers: the suites of `directory` and which of their classes are split or run alone."""
    directory: Path
    suites: tuple[str, ...]
    split: dict = dataclasses.field(default_factory=dict)
    alone: dict = dataclasses.field(default_factory=dict)


@dataclasses.dataclass
class Unit:
    suite: str
    name: str  # the class's qualified name
    share: int  # 1 to `shares`
    shares: int
    ids: list
    alone: bool = False
    # filled by the run
    problems: list = dataclasses.field(default_factory=list)
    tally: "dict | None" = None
    output: str = ""
    seconds: float = 0.0

    def label(self) -> str:
        cut = f" [{self.share}/{self.shares}]" if self.shares > 1 else ""
        return f"{self.suite}.{self.name}{cut}"


def table_problems(table: Table) -> list[str]:
    """What is wrong with the table itself, before anything runs."""
    problems = []
    on_disk = sorted(p.stem for p in table.directory.glob("test_*.py"))
    if not table.suites:
        problems.append("the table holds no suite")
    for name, count in sorted(collections.Counter(table.suites).items()):
        if count > 1:
            problems.append(f"{name} is in the table {count} times")
    for name in on_disk:
        if name not in table.suites:
            problems.append(f"{name}.py is on disk and not in the table of suites")
    for name in table.suites:
        if name not in on_disk:
            problems.append(f"{name} is in the table and there is no {name}.py")
    for suite, cls in sorted(table.split):
        n = table.split[(suite, cls)]
        if suite not in table.suites:
            problems.append(f"the split table names {suite}.{cls}, and {suite} is no suite")
        if not isinstance(n, int) or isinstance(n, bool) or n < 2:
            problems.append(f"the split table cuts {suite}.{cls} into {n!r} parts, not 2 or more")
        if (suite, cls) in table.alone:
            problems.append(f"{suite}.{cls} is both split and run alone")
    for suite, cls in sorted(table.alone):
        if suite not in table.suites:
            problems.append(f"the list of classes that run alone names {suite}.{cls}, and {suite} is no suite")
    return problems


# ---------------------------------------------------------------------------
# The two child processes: the listing of a suite, and a unit's run
# ---------------------------------------------------------------------------

def load_suite(directory: str, suite: str) -> list:
    """The tests of a suite as `python3 <directory>/<suite>.py` would load them (unittest's own loader on the module,
    so `load_tests` and classes made at import are seen), flattened in the loader's order."""
    sys.path.insert(0, directory)
    sys.argv = [str(Path(directory) / f"{suite}.py")]
    module = importlib.import_module(suite)
    wanted, found = Path(directory) / f"{suite}.py", getattr(module, "__file__", None)
    if found is None or Path(found).resolve() != wanted.resolve():
        raise SystemExit(f"importing {suite} gives {found}, not {wanted}: the tests of the suite file would not run")
    tests = []

    def walk(node) -> None:
        if isinstance(node, unittest.TestCase):
            if type(node).__module__ == "unittest.loader":
                raise SystemExit(f"the loader could not load a test: {node.id()}: {getattr(node, '_exception', '')}")
            tests.append(node)
            return
        if type(node) is not unittest.TestSuite:
            raise SystemExit(f"{suite} holds a suite class of its own ({type(node).__qualname__}), which the runner "
                             "does not take apart")
        for child in node:
            walk(child)

    walk(unittest.defaultTestLoader.loadTestsFromModule(module))
    return tests


def write_once(path: str, data) -> None:
    """The one result of a child process: a second writer (a forked copy that ran on) is an error."""
    with open(path, "x", encoding="utf-8") as f:
        json.dump(data, f)


def child_list(directory: str, suite: str, result_path: str) -> int:
    tests = load_suite(directory, suite)
    write_once(result_path, [[type(t).__module__, type(t).__qualname__, t.id()] for t in tests])
    return 0


class Recording(unittest.TextTestResult):
    """unittest's result, plus the ids that ran and each one's outcome."""

    # the worst outcome of a test stands (a test with subtests reports more than one)
    RANK = {"ok": 0, "skip": 1, "expected failure": 2, "unexpected success": 3, "failure": 4, "error": 5}

    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.ran: list[str] = []
        self.outcomes: dict[str, str] = {}

    def note(self, test, outcome: str) -> None:
        test = getattr(test, "test_case", test)  # a subtest reports for its test
        if not isinstance(test, unittest.TestCase):
            return  # a fixture's error holder: it is counted in the errors, it is no test
        name = test.id()
        if name not in self.outcomes or self.RANK[outcome] > self.RANK[self.outcomes[name]]:
            self.outcomes[name] = outcome

    def startTest(self, test):
        self.ran.append(test.id())
        super().startTest(test)

    def addSuccess(self, test):
        self.note(test, "ok")
        super().addSuccess(test)

    def addError(self, test, err):
        self.note(test, "error")
        super().addError(test, err)

    def addFailure(self, test, err):
        self.note(test, "failure")
        super().addFailure(test, err)

    def addSkip(self, test, reason):
        self.note(test, "skip")
        super().addSkip(test, reason)

    def addExpectedFailure(self, test, err):
        self.note(test, "expected failure")
        super().addExpectedFailure(test, err)

    def addUnexpectedSuccess(self, test):
        self.note(test, "unexpected success")
        super().addUnexpectedSuccess(test)

    def addSubTest(self, test, subtest, err):
        if err is not None:
            self.note(test, "failure" if issubclass(err[0], test.failureException) else "error")
        super().addSubTest(test, subtest, err)


COUNTS = ("tests_run", "failures", "errors", "skipped", "expected_failures", "unexpected_successes")
BAD_OUTCOMES = ("failure", "error", "unexpected success")


def child_unit(spec_path: str, result_path: str) -> int:
    with open(spec_path, encoding="utf-8") as f:
        spec = json.load(f)
    wanted = set(spec["ids"])
    tests = [t for t in load_suite(spec["directory"], spec["suite"]) if t.id() in wanted]
    runner = unittest.TextTestRunner(resultclass=Recording, warnings="default")
    result = runner.run(unittest.TestSuite(tests))
    tally = {"ran": result.ran, "outcomes": result.outcomes, "tests_run": result.testsRun,
             "failures": len(result.failures), "errors": len(result.errors), "skipped": len(result.skipped),
             "expected_failures": len(result.expectedFailures),
             "unexpected_successes": len(result.unexpectedSuccesses)}
    write_once(result_path, tally)
    return 0 if result.wasSuccessful() else 1


# ---------------------------------------------------------------------------
# The parent
# ---------------------------------------------------------------------------

def harness():
    """run_tests.py, for the job count and for stopping a child with all that it started."""
    sys.path.insert(0, str(HERE))
    import run_tests
    return run_tests


def run_child(args: list, output_path: Path, env: "dict | None" = None) -> int:
    """Runs this file as a child, in a session of its own, its stdout and stderr in one file (never a pipe: what a test
    leaves running cannot hold it open); what it leaves behind is killed.  `env` None is this process's environment.
    Returns the exit status."""
    rt = harness()
    with open(output_path, "wb") as out:
        proc = rt.start_tracked([sys.executable, str(Path(__file__).resolve()), *args], stdout=out,
                                stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, env=env)
        try:
            try:
                proc.wait()
            except BaseException:
                rt.kill_process_tree(proc.pid)
                rt.reap_bounded(proc.wait)
                raise
            rt.kill_process_tree(proc.pid, reaped=True)
        finally:
            rt.untrack_group(proc.pid)
    return proc.returncode


def how_it_ended(status: int) -> str:
    return f"killed by signal {-status}" if status < 0 else f"exit status {status}"


def list_suite(table: Table, suite: str, work: Path) -> "tuple[list, str]":
    """([(module, class, id)], "") of a suite, or ([], what went wrong)."""
    result, log = work / f"list-{suite}.json", work / f"list-{suite}.log"
    status = run_child(["--child-list", str(table.directory), suite, str(result)], log)
    output = log.read_text(encoding="utf-8", errors="replace")
    if status != 0 or not result.is_file():
        return [], f"{suite} cannot be listed ({how_it_ended(status)}):\n{output}"
    return [tuple(row) for row in json.loads(result.read_text(encoding="utf-8"))], ""


def units_of(table: Table, suite: str, listed: list) -> "tuple[list, list]":
    """The suite's units, in the loader's order, and what is wrong with its listing."""
    problems = []
    if not listed:
        problems.append(f"{suite} lists no test: an empty set must not pass")
    for name, count in sorted(collections.Counter(row[2] for row in listed).items()):
        if count > 1:
            problems.append(f"{suite} lists {name} {count} times")
    classes: dict = {}
    for module, cls, name in listed:
        classes.setdefault((module, cls), []).append(name)
    names = collections.Counter(cls for _module, cls in classes)
    for listing, what in ((table.split, "the split table"), (table.alone, "the list of classes that run alone")):
        for named_suite, cls in sorted(listing):
            if named_suite == suite and names[cls] != 1:
                problems.append(f"{what} names {suite}.{cls}, which matches {names[cls]} classes of the suite")
    units = []
    for (_module, cls), ids in classes.items():
        shares = min(table.split.get((suite, cls), 1), len(ids))
        for k in range(shares):
            units.append(Unit(suite, cls, k + 1, shares, ids[k::shares], alone=(suite, cls) in table.alone))
    return units, problems


def check_tally(unit: Unit, status: int, tally) -> list[str]:
    """What is wrong with a unit's run, from the tally it wrote and how it ended; [] is the only pass."""
    keys = {"ran", "outcomes", *COUNTS}
    if not isinstance(tally, dict) or set(tally) != keys \
            or not all(type(tally[k]) is int and tally[k] >= 0 for k in COUNTS) \
            or not isinstance(tally["ran"], list) or not isinstance(tally["outcomes"], dict):
        return [f"its tally cannot be read ({how_it_ended(status)})"]
    problems = []
    given, ran = collections.Counter(unit.ids), collections.Counter(tally["ran"])
    if given != ran:
        missing, extra = sorted((given - ran).elements()), sorted((ran - given).elements())
        if missing:
            problems.append(f"{len(missing)} of its {len(unit.ids)} tests did not run: {', '.join(missing[:5])}")
        if extra:
            problems.append(f"{len(extra)} runs of tests it was not given: {', '.join(extra[:5])}")
    if tally["tests_run"] != len(tally["ran"]):
        problems.append(f"unittest counted {tally['tests_run']} tests, {len(tally['ran'])} started")
    silent = sorted(set(tally["ran"]) - set(tally["outcomes"]))
    if silent:
        problems.append(f"{len(silent)} tests started and have no outcome: {', '.join(silent[:5])}")
    bad = sorted(name for name, outcome in tally["outcomes"].items() if outcome in BAD_OUTCOMES)
    failed = bool(bad) or tally["failures"] or tally["errors"] or tally["unexpected_successes"]
    if failed:
        problems.append(f"{tally['failures']} failures, {tally['errors']} errors, "
                        f"{tally['unexpected_successes']} unexpected successes"
                        + (f": {', '.join(bad[:5])}" if bad else ""))
    if status != (1 if failed else 0):
        problems.append(f"it ended with {how_it_ended(status)}, against its own tally")
    return problems


def run_unit(table: Table, unit: Unit, number: int, work: Path) -> Unit:
    spec, result, log = work / f"unit-{number}.spec", work / f"unit-{number}.json", work / f"unit-{number}.log"
    spec.write_text(json.dumps({"directory": str(table.directory), "suite": unit.suite, "ids": unit.ids}),
                    encoding="utf-8")
    started = time.monotonic()
    env = None if unit.alone else {**os.environ, "CERASTES_JOBS": "1"}
    status = run_child(["--child-unit", str(spec), str(result)], log, env)
    unit.seconds = time.monotonic() - started
    unit.output = log.read_text(encoding="utf-8", errors="replace")
    try:
        tally = json.loads(result.read_text(encoding="utf-8"))
    except FileNotFoundError:
        unit.problems = [f"it printed no tally ({how_it_ended(status)})"]
        return unit
    except (OSError, ValueError):
        unit.problems = [f"its tally cannot be read ({how_it_ended(status)})"]
        return unit
    unit.problems = check_tally(unit, status, tally)
    if unit.problems[:1] != [f"its tally cannot be read ({how_it_ended(status)})"]:
        unit.tally = tally
    return unit


def report_unit(unit: Unit, out) -> None:
    alone = " (alone)" if unit.alone else ""
    if not unit.problems:
        print(f"ok    {unit.label()}: {len(unit.ids)} tests, {unit.seconds:.1f} s{alone}", file=out, flush=True)
        return
    print(f"FAIL  {unit.label()}: {unit.seconds:.1f} s{alone}", file=out)
    for problem in unit.problems:
        print(f"      {problem}", file=out)
    print(f"---- the output of {unit.label()}\n{unit.output.rstrip()}\n---- end of {unit.label()}", file=out, flush=True)


def run(table: Table, jobs: int, out=None) -> int:
    out = sys.stdout if out is None else out
    problems = table_problems(table)
    if problems:
        for problem in problems:
            print(f"run_selftests: {problem}", file=out)
        print("run_selftests: FAILED: the table of suites is wrong; no test ran", file=out, flush=True)
        return 1
    started = time.monotonic()
    with tempfile.TemporaryDirectory(prefix="cerastes-selftests-") as tmp, \
            concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        work = Path(tmp)
        listings = list(pool.map(lambda suite: list_suite(table, suite, work), table.suites))
        units: list = []
        listed_ids: dict = {}
        for suite, (listed, error) in zip(table.suites, listings):
            listed_ids[suite] = [row[2] for row in listed]
            if error:
                problems.append(error)
                continue
            of_suite, wrong = units_of(table, suite, listed)
            units += of_suite
            problems += wrong
        for problem in problems:
            print(f"run_selftests: {problem}", file=out, flush=True)
        order = [u for u in units if not u.alone] + [u for u in units if u.alone]
        numbers = {id(u): n for n, u in enumerate(order)}
        together = [u for u in order if not u.alone]
        # the shares of a split class first (they are the long ones); the lines still come in `order`
        futures = {id(u): pool.submit(run_unit, table, u, numbers[id(u)], work)
                   for u in sorted(together, key=lambda u: u.shares == 1)}
        for unit in together:
            report_unit(futures[id(unit)].result(), out)
        for unit in order:
            if unit.alone:
                report_unit(run_unit(table, unit, numbers[id(unit)], work), out)

    failed = [u for u in units if u.problems]
    total = 0
    print(file=out)
    for suite in table.suites:
        of_suite = [u for u in units if u.suite == suite]
        tallies = [u.tally for u in of_suite if u.tally is not None]
        counts = {k: sum(t[k] for t in tallies) for k in COUNTS}
        ran = collections.Counter(name for t in tallies for name in t["ran"])
        listed = collections.Counter(listed_ids[suite])
        if ran != listed:
            problems.append(f"{suite}: {sum(listed.values())} tests are listed and {sum(ran.values())} ran; "
                            f"not run: {', '.join(sorted((listed - ran).elements())[:5]) or 'none'}; "
                            f"not listed or run twice: {', '.join(sorted((ran - listed).elements())[:5]) or 'none'}")
            print(f"run_selftests: {problems[-1]}", file=out)
        total += counts["tests_run"]
        print(f"{suite}: {counts['tests_run']} of {sum(listed.values())} tests run, {counts['failures']} failures, "
              f"{counts['errors']} errors, {counts['skipped']} skipped, {counts['expected_failures']} expected "
              f"failures, {counts['unexpected_successes']} unexpected successes, {len(of_suite)} units, "
              f"{sum(u.seconds for u in of_suite):.0f} s", file=out)
    wall = time.monotonic() - started
    if failed or problems:
        print(f"run_selftests: FAILED: {len(failed)} units failed, {len(problems)} other problems "
              f"({', '.join(u.label() for u in failed[:10])})", file=out, flush=True)
        return 1
    print(f"run_selftests: OK: {len(table.suites)} suites, {total} tests in {len(units)} units, {wall:.0f} s at "
          f"{jobs} jobs", file=out, flush=True)
    return 0


def run_serial(table: Table) -> int:
    problems = table_problems(table)
    if problems:
        for problem in problems:
            print(f"run_selftests: {problem}")
        return 1
    for suite in table.suites:
        print(f"run_selftests: {suite}", flush=True)
        status = subprocess.run([sys.executable, str(table.directory / f"{suite}.py")], check=False).returncode
        if status != 0:
            print(f"run_selftests: FAILED: {suite}: {how_it_ended(status)}", flush=True)
            return 1
    print(f"run_selftests: OK: {len(table.suites)} suites, one after the other", flush=True)
    return 0


def main(argv: list[str]) -> int:
    if argv[:1] == ["--child-list"] and len(argv) == 4:
        return child_list(argv[1], argv[2], argv[3])
    if argv[:1] == ["--child-unit"] and len(argv) == 3:
        return child_unit(argv[1], argv[2])
    table = Table(HERE, SUITES, SPLIT, ALONE)
    rt = harness()
    if argv == ["--serial"]:
        return run_serial(table)
    try:
        if argv == []:
            jobs = rt.default_jobs()
        elif len(argv) == 2 and argv[0] == "--jobs" and argv[1].isascii() and argv[1].isdigit() and int(argv[1]) > 0:
            jobs = int(argv[1])
        else:
            print("usage: run_selftests.py [--jobs N | --serial]", file=sys.stderr)
            return 2
    except rt.UsageError as e:
        print(f"run_selftests: {e}", file=sys.stderr)
        return 2
    return run(table, jobs)


if __name__ == "__main__":
    # a stop kills the units and all they started.  Not in a child: its tests must find the signals as
    # `python3 <suite>.py` leaves them.
    if sys.argv[1:2] not in (["--child-list"], ["--child-unit"]):
        harness().install_stop_handlers()
    sys.exit(main(sys.argv[1:]))
