#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The parts of the full check (decision 0016 item 15): scripts/check.sh with CERASTES_CHECK_PART set runs one part
of the check, so that the nightly run can spread it over several jobs, each well under GitHub's six hours.

  check_parts.py validate PART          the part's name and its environment (exit 2 when wrong)
  check_parts.py runs PART STAGE        prints `yes` when PART runs the stage `step "STAGE"` of check.sh, `no` when not
                                        (exit 0 either way: any other exit is an error, which check.sh does not read as `no`;
                                        in the PR tier, CERASTES_CHECK_BASE set, the token table is `no` in every part)
  check_parts.py tests PART             the test files PART runs, one repository-relative path per line
  check_parts.py run-tests PART [--time-limit-report=FILE]
                                        scripts/run_tests.py over exactly those files (--pr-base=$CERASTES_CHECK_BASE in the PR tier;
                                        the option is passed on, and with it the exit status may be 75: check.sh's keep-going mode)
  check_parts.py second-pass PART [--time-limit-report=FILE]
                                        the second pass of PART (`libcxx` or `long`): scripts/run_tests.py --stdlib=libc++ over the
                                        tests that pass selects among PART's, with --pr-base and the report option as above
  check_parts.py vir PART DIR COUNT     the VIR self-test's cases in DIR (COUNT of them): the share of PART is run
                                        through the harness (--pr-base likewise) and linted
  check_parts.py verify [N ...]         the partition self-check over this tree: for each N (default: the counts
                                        in scripts/ci_toolchains.toml and 1 to 9), every test is in exactly one
                                        part, and the long tests are in `long` only

PART is one of
  static          every stage that needs no test run: the lint, the EDG configuration, the harness self-tests, the
                  token table, the walker oracle, the run-time contracts and the docs
  tests-K-of-N    the tests whose path hashes to slice K of N (1 <= K <= N), the Viper lint of what they leave, and
                  the K-th slice of the VIR self-test's cases with their lint
  long            the tests under tests/long (it needs CERASTES_LONG=1: it is the long tier, decision 0057)
  libcxx          the second pass (record 0083 item 9), Linux only: run_tests.py --stdlib=libc++ over the tests that pass
                  selects outside tests/long (those under tests/long are the part `long`'s second pass).  It is a second run
                  of tests that the slices run, not a slice: the partition does not know it and its Viper is not linted
and, with none of them set (CERASTES_CHECK_PART unset or empty), the whole check as before.  The first three stages
of check.sh (the EDG tree, the vlibc tree and the build), the generation of the VIR cases and the two reports at the
end are in every part: they are what the other stages stand on.

The slice of a file is a hash of its path (SHA-256 of the repository-relative POSIX path, first 8 bytes, modulo N,
plus 1): the same on every machine and in every run, balanced by count, and a test that is added lands in a slice by
itself, so no test can fall outside every part.  Every test run and every VIR case count (`run-tests` and `vir`
check the whole partition of the current tree before they run their share) so that a test lost by a change of this
file fails the part loudly.  CERASTES_LONG must be 1 for `long` and nothing else.

The PR tier in parts (decision 0016 item 15, question 656): a pull request or a push runs `static` and `tests-K-of-N` with
CERASTES_CHECK_BASE set, the commit it is compared with, as for the unsplit tier (item 14).  The tier's choice of the tests
whose Silicon runs is made one test at a time (run_tests.py's PrTier.selects: changed since the merge base, a doc example,
a changed helper it includes, or the fixed 1-in-8 sample by path), so each part gets `--pr-base=$CERASTES_CHECK_BASE` for
its own files and the parts together make exactly the Silicon runs the unsplit tier made; a changed test is in the one part
its path hashes to, and runs there.  The stages are the unsplit tier's: the token table, which the unsplit PR tier does not
run (its build/vpr is partial), is `no` in every part.  `long` is never in the PR tier: the base with `long` is refused.
"""

from __future__ import annotations

import hashlib
import os
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import run_tests as rt  # noqa: E402  (the same discovery as the harness: the two cannot drift)

ROOT = rt.ROOT
# the one option of the harness that `run-tests` passes on (check.sh with CERASTES_CHECK_KEEP_GOING=1)
REPORT_OPTION = "--time-limit-report="
# the kinds of part: the one list behind PART_RE, parse and the CI matrix's self-test (ci_profile.part_names)
PART_KINDS = ("static", "long", "libcxx", "tests")
PART_RE = re.compile(r"(" + "|".join(k for k in PART_KINDS if k != "tests") + r"|tests-([1-9][0-9]*)-of-([1-9][0-9]*))\Z",
                     re.ASCII)
MAX_SLICES = 64

# Each stage of check.sh (its `step "..."` name) and who runs it.
#   all      every part (what the others stand on, and the reports)
#   static   the part `static` only
#   slices   the parts `tests-K-of-N` and `long` (the stage is the run of their tests and what follows from it)
#   second   the parts `libcxx` and `long` (the second pass, record 0083 item 9; check.sh runs it on Linux only)
# The part `libcxx` runs the stages `all` and `second`, no other
STAGES = {
    "edg tree": "all",
    "vlibc tree": "all",
    "build": "all",
    "lint": "static",
    "edg configuration": "static",
    "harness self-test": "static",
    "tests": "slices",
    "second pass": "second",
    "viper lint": "slices",
    "vir self-test": "all",  # the cases are generated everywhere (15 s); only `tests-K-of-N` runs its share of them
    "token table": "static",
    "walker oracle": "static",
    "run-time contracts": "static",
    "docs": "static",
}


# The stage the unsplit PR tier does not run (check.sh: `if [[ -z "$pr_base" ]]`), so no part of it runs it either.
PR_TIER_SKIPS = "token table"


class PartError(Exception):
    pass


def pr_base(environ: "dict[str, str] | os._Environ[str] | None" = None) -> str:
    """The PR tier's base, CERASTES_CHECK_BASE, as check.sh reads it (`${CERASTES_CHECK_BASE:-}`: unset and empty are the
    full check): the one place this file reads it."""
    environ = os.environ if environ is None else environ
    return environ.get("CERASTES_CHECK_BASE", "")


def parse(part: str) -> tuple[str, int, int]:
    """(kind, K, N) of a part's name: ("static", 0, 0), ("long", 0, 0), ("libcxx", 0, 0) or ("tests", K, N)."""
    m = PART_RE.match(part)
    if m is None:
        raise PartError(f"`{part}` is not a part of the check: static, long, libcxx or tests-K-of-N")
    if m.group(1) in PART_KINDS:
        return (m.group(1), 0, 0)
    k, n = int(m.group(2)), int(m.group(3))
    if not 1 <= k <= n <= MAX_SLICES:
        raise PartError(f"`{part}`: K must be between 1 and N, and N at most {MAX_SLICES}")
    return ("tests", k, n)


def slice_of(name: str, n: int) -> int:
    """The slice (1 to n) of a path: a hash, so that it is the same everywhere and a new file lands by itself."""
    digest = hashlib.sha256(name.encode("utf-8")).digest()
    return int.from_bytes(digest[:8], "big") % n + 1


def part_of(name: str, long: bool, n: int) -> str:
    """The one part (of the n-slice partition) that runs the test `name` (a repository-relative POSIX path)."""
    return "long" if long else f"tests-{slice_of(name, n)}-of-{n}"


def validate(part: str, environ: "dict[str, str] | os._Environ[str] | None" = None, platform: str = sys.platform) -> None:
    environ = os.environ if environ is None else environ
    kind, _, _ = parse(part)
    if kind == "libcxx" and platform == "darwin":
        raise PartError("the part `libcxx` is Linux's second pass: macOS reads libc++ in every part (record 0083 item 9)")
    if kind == "long" and pr_base(environ):
        raise PartError("the part `long` cannot be combined with the PR tier (CERASTES_CHECK_BASE), which never runs "
                        "tests/long (decision 0057)")
    long_tier = environ.get("CERASTES_LONG", "0")
    if kind == "long" and long_tier != "1":
        raise PartError("the part `long` is the long tier: set CERASTES_LONG=1 (decision 0057)")
    if kind != "long" and long_tier == "1":
        raise PartError(f"CERASTES_LONG=1 belongs to the part `long`, not to `{part}`: the long tests are in no "
                        "other part")


def runs(part: str, stage: str, environ: "dict[str, str] | os._Environ[str] | None" = None) -> bool:
    kind, _, _ = parse(part)
    if stage not in STAGES:
        raise PartError(f"no stage `{stage}` (check.sh's steps are: {', '.join(STAGES)})")
    if stage == PR_TIER_SKIPS and pr_base(environ):
        return False  # the unsplit PR tier does not run it either (check.sh: its build/vpr is partial)
    who = STAGES[stage]
    if kind == "libcxx":
        return who in ("all", "second")  # not "viper lint": the pass leaves nothing in build/vpr
    if who == "second":
        return kind == "long"
    return who == "all" or (who == "static" and kind == "static") or (who == "slices" and kind != "static")


def universe(root: Path = ROOT) -> list[tuple[str, bool]]:
    """Every test of the default selection (tests/ and the documentation examples), as (path, long), in
    run_tests.py's own order: discover, with no test dropped or added."""
    sel = rt.discover(rt.default_paths())
    out = []
    for f in sel.tests:
        try:
            name = f.relative_to(root).as_posix()
        except ValueError:
            name = f.resolve().relative_to(root.resolve()).as_posix()
        out.append((name, rt.is_long(f)))
    return out


def select_tests(part: str, tests: list[tuple[str, bool]]) -> list[str]:
    kind, k, n = parse(part)
    if kind == "static":
        return []
    if kind == "long":
        return [name for name, long in tests if long]
    if kind == "libcxx":  # the harness's own predicate
        return [name for name, long in tests if not long and rt.second_pass_selects(ROOT / name)]
    return [name for name, long in tests if not long and slice_of(name, n) == k]


def pass_share(part: str, tests: list[tuple[str, bool]]) -> list[str]:
    """The files the second pass of `part` runs: `libcxx` the harness's selection outside tests/long, `long` the harness's
    selection inside it, every other part none."""
    kind, _, _ = parse(part)
    if kind == "libcxx":
        return select_tests(part, tests)
    if kind == "long":
        return [name for name in select_tests(part, tests) if rt.second_pass_selects(ROOT / name)]
    return []


def partition_problems(names: list[str], n: int, longs: "set[str] | frozenset[str]" = frozenset()) -> list[str]:
    """What is wrong with the n-slice partition of `names` (the long ones among them named by `longs`): a name
    in no part, in two, in a part it does not belong to, or counted twice in the full list."""
    problems = []
    if len(names) != len(set(names)):
        problems.append("the full list names a test twice")
    parts = [f"tests-{k}-of-{n}" for k in range(1, n + 1)] + ["long"]
    tests = [(name, name in longs) for name in names]
    shares = {part: select_tests(part, tests) for part in parts}
    seen: dict[str, str] = {}
    for part, share in shares.items():
        for name in share:
            if name in seen:
                problems.append(f"`{name}` is in {seen[name]} and in {part}")
            seen[name] = part
    for name in names:
        if name not in seen:
            problems.append(f"`{name}` is in no part")
        elif seen[name] != part_of(name, name in longs, n):
            problems.append(f"`{name}` is in {seen[name]}, not in {part_of(name, name in longs, n)}")
    extra = sorted(set(seen) - set(names))
    problems += [f"`{name}` is in a part and not in the full list" for name in extra]
    if sum(len(share) for share in shares.values()) != len(names):
        problems.append("the parts' lists do not add up to the full list")
    return problems


def default_counts() -> list[int]:
    counts = set(range(1, 10))
    try:
        import tomllib
        data = tomllib.loads((HERE / "ci_toolchains.toml").read_text(encoding="utf-8"))
        for value in data.get("parts", {}).values():
            if isinstance(value, int) and not isinstance(value, bool):
                counts.add(value)
    except (OSError, ValueError):
        pass
    return sorted(counts)


def verify(counts: list[int], tests: "list[tuple[str, bool]] | None" = None) -> list[str]:
    tests = universe() if tests is None else tests
    names = [name for name, _ in tests]
    longs = frozenset(name for name, long in tests if long)
    problems = []
    for n in counts:
        problems += [f"N={n}: {p}" for p in partition_problems(names, n, longs)]
    return problems


def vir_files(directory: Path, count: int) -> list[Path]:
    files = sorted(directory.glob("*.vpr"))
    if len(files) != count:
        raise PartError(f"{directory} holds {len(files)} cases, the VIR self-test stated {count}")
    return files


def vir_share(part: str, files: list[Path]) -> list[Path]:
    kind, k, n = parse(part)
    if kind != "tests":
        return []
    return [f for f in files if slice_of(f.name, n) == k]


def vir_problems(files: list[Path], n: int) -> list[str]:
    names = [f.name for f in files]
    problems = []
    if len(names) != len(set(names)):
        problems.append("two cases have one name")
    shares = [{f.name for f in vir_share(f"tests-{k}-of-{n}", files)} for k in range(1, n + 1)]
    if sum(len(s) for s in shares) != len(names) or set().union(*shares) != set(names):
        problems.append(f"the {n} shares of the VIR cases are not a partition of the {len(names)} cases")
    return problems


def pr_args(environ: "dict[str, str] | os._Environ[str] | None" = None) -> list[str]:
    """What the PR tier adds to a run of run_tests.py: its base, as the unsplit tier passes it (empty: the full check)."""
    base = pr_base(environ)
    return [f"--pr-base={base}"] if base else []


def run_tests_of(part: str, extra: "tuple[str, ...]" = ()) -> int:
    validate(part)  # check.sh validated it too: no part ever runs under an environment it refuses
    kind, _, n = parse(part)
    if kind == "libcxx":
        raise PartError("the part `libcxx` is the second pass alone: `check_parts.py second-pass libcxx`")
    tests = universe()
    if kind == "tests":
        problems = partition_problems([name for name, _ in tests], n, frozenset(name for name, long in tests if long))
        if problems:
            for p in problems[:20]:
                print(f"check_parts.py: {p}", file=sys.stderr)
            return 1
    return run_share(part, select_tests(part, tests), tests, extra)


def run_share(part: str, share: list[str], tests: list[tuple[str, bool]], extra: "tuple[str, ...]",
              library: "tuple[str, ...]" = ()) -> int:
    print(f"check_parts.py: {part}: {len(share)} of {len(tests)} test files")
    if not share:
        print(f"check_parts.py: {part} has no test file", file=sys.stderr)
        return 1
    rt.install_stop_handlers()
    return rt.main([*pr_args(), *library, *extra, *(str(ROOT / name) for name in share)])


def run_second_pass_of(part: str, extra: "tuple[str, ...]" = ()) -> int:
    validate(part)
    if parse(part)[0] not in ("libcxx", "long"):
        raise PartError(f"the part `{part}` has no second pass (`libcxx` and `long` do)")
    tests = universe()
    return run_share(part, pass_share(part, tests), tests, extra, (f"--stdlib={rt.PASS_LIBRARY}",))


def run_vir(part: str, directory: Path, count: int) -> int:
    validate(part)
    kind, _, n = parse(part)
    if kind != "tests":
        return 0
    files = vir_files(directory, count)
    problems = vir_problems(files, n)
    if problems:
        for p in problems:
            print(f"check_parts.py: {p}", file=sys.stderr)
        return 1
    share = vir_share(part, files)
    print(f"check_parts.py: {part}: {len(share)} of {len(files)} VIR cases")
    if not share:
        print(f"check_parts.py: {part} has no VIR case", file=sys.stderr)
        return 1
    rt.install_stop_handlers()
    status = rt.main([*pr_args(), "--expect-passed", str(len(share)), *map(str, share)])
    if status:
        return status
    return subprocess.run([sys.executable, str(HERE / "lint_viper.py"), *map(str, share)], check=False).returncode


def main(argv: list[str]) -> int:
    try:
        if argv[:1] == ["validate"] and len(argv) == 2:
            validate(argv[1])
            return 0
        if argv[:1] == ["runs"] and len(argv) == 3:
            print("yes" if runs(argv[1], argv[2]) else "no")
            return 0
        if argv[:1] == ["tests"] and len(argv) == 2:
            share = select_tests(argv[1], universe())
            if share:
                print("\n".join(share))
            return 0
        if argv[:1] == ["run-tests"] and len(argv) == 2:
            return run_tests_of(argv[1])
        if argv[:1] == ["run-tests"] and len(argv) == 3 and argv[2].startswith(REPORT_OPTION) \
                and len(argv[2]) > len(REPORT_OPTION):
            return run_tests_of(argv[1], (argv[2],))
        if argv[:1] == ["second-pass"] and len(argv) == 2:
            return run_second_pass_of(argv[1])
        if argv[:1] == ["second-pass"] and len(argv) == 3 and argv[2].startswith(REPORT_OPTION) \
                and len(argv[2]) > len(REPORT_OPTION):
            return run_second_pass_of(argv[1], (argv[2],))
        if argv[:1] == ["vir"] and len(argv) == 4 and argv[3].isdigit():
            return run_vir(argv[1], Path(argv[2]), int(argv[3]))
        if argv[:1] == ["verify"] and all(a.isdigit() for a in argv[1:]):
            counts = [int(a) for a in argv[1:]] or default_counts()
            problems = verify(counts)
            for p in problems[:50]:
                print(f"check_parts.py: {p}", file=sys.stderr)
            if problems:
                return 1
            tests = universe()
            print(f"check_parts.py: {len(tests)} test files, {sum(1 for _, long in tests if long)} long: "
                  f"a partition for N in {counts}")
            return 0
    except (PartError, rt.UsageError) as e:
        print(f"check_parts.py: {e}", file=sys.stderr)
        return 2
    print(__doc__.strip(), file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
