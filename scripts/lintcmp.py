#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Set difference of two Viper lints' problem lines over corpora (decision 0064 item 17, method item 5 of
.claude/plans/m4-5e1e2f-arrays-of-structures.md).

    lintcmp.py --base <lint dir|lint_viper.py> [--new <lint dir|lint_viper.py>] [--jobs N] [--out PREFIX]
               [--skip REGEX] [--strict-lines] <corpus dir | .vpr file>...

Both lints judge every `.vpr` (with its `.vpr.map`, when there is one) under each corpus.  A problem line is
`path:line: message`, as `lint_viper.py` prints it.  Per corpus the tool prints the number of files and of problem
lines under each lint, the lines the NEW lint reports that the BASE lint does not (`new-not-in-base`: refused now),
and the lines the BASE lint reports that the NEW lint does not (`gone`: clean now), with the `gone` lines classified
by the site they stand at (a kept-flag row, an amount, a guard, other), because a rule of the lint that is not
allowed to loosen an amount, a guard or a kept flag (question 357) must show none there.  A FILE newly refused (clean
under BASE, a problem under NEW) is the failure the method names: "no real file newly refused".  Exit status: 0 when
no file is newly refused (with `--strict-lines`: no line is newly refused either), 1 otherwise, 2 for usage.

Without --new the BASE lint alone judges and the difference is empty by construction: the reference run, whose `--out` files are the
problem lines to compare later lints with.  A lint directory is a tree with `scripts/lint_viper.py` AND `internal/decisions/` (the lint reads the records its tags name from the
tree above its own `scripts/`; a bare copy of scripts/ reports every tag as unknown): `git archive <rev> scripts internal/decisions`.
The job count is `--jobs`, else `CERASTES_JOBS`, else 1 (the box rule of the session: a total of 24 jobs).  With
`--out PREFIX` each corpus writes `PREFIX.<n>.base`, `.new`, `.NEW` and `.GONE`, sorted problem lines.
"""

import argparse
import collections
import importlib.util
import multiprocessing
import os
import re
import sys
from pathlib import Path

_LINT_CACHE: dict[str, object] = {}
_LOADED: dict[str, object] = {}


def lint_path(spec: str) -> Path:
    """`spec` as the path of a lint_viper.py: a directory holds it directly or under scripts/."""
    p = Path(spec)
    if p.is_dir():
        for cand in (p / "lint_viper.py", p / "scripts" / "lint_viper.py"):
            if cand.is_file():
                return cand
        raise FileNotFoundError(f"no lint_viper.py under {spec}")
    if p.is_file():
        return p
    raise FileNotFoundError(spec)


def _sibling_modules(directory: Path) -> set[str]:
    """The names a lint in `directory` can import from its own directory: its `.py` files and its packages (not this tool's own)."""
    names = {p.stem for p in directory.glob("*.py")} | {p.name for p in directory.iterdir() if p.is_dir() and (p / "__init__.py").exists()}
    return names - {"lintcmp", __name__}


def _lives_in(module, directory: Path) -> bool:
    file = getattr(module, "__file__", None)
    return file is not None and Path(file).resolve().parent == directory.resolve()


def load_lint(spec: str, tag: str):
    """The module of the lint at `spec`, loaded under the name `tag` (the lint's own directory is on sys.path while it loads: it imports its sibling `run_tests`)."""
    path = lint_path(spec).resolve()
    key = f"{tag}:{path}"
    if key in _LINT_CACHE:
        return _LINT_CACHE[key]
    # the lint imports its siblings by name (`import run_tests as rt`): a module of that name that the process holds from ANOTHER directory (the other lint's, this tool's neighbours) is set aside while the lint
    # loads, and what the load imports is dropped afterwards, so that each lint holds its own sibling (a pair that differs in `run_tests.py`, e.g. in its table of Viper error ids, was judged by the first
    # one's) and the process's own modules stay where they are
    siblings = _sibling_modules(path.parent)
    aside = {n: sys.modules.pop(n) for n in siblings if n in sys.modules and not _lives_in(sys.modules[n], path.parent)}
    before = set(sys.modules)
    sys.path.insert(0, str(path.parent))
    try:
        module_spec = importlib.util.spec_from_file_location(f"lintcmp_{tag}", str(path))
        module = importlib.util.module_from_spec(module_spec)
        sys.modules[f"lintcmp_{tag}"] = module
        module_spec.loader.exec_module(module)
    finally:
        sys.path.pop(0)
        for n in siblings:
            if n not in before and n in sys.modules:
                del sys.modules[n]
        sys.modules.update(aside)
    _LINT_CACHE[key] = module
    return module


def job_count(arg: int | None) -> int:
    if arg is not None:
        return max(arg, 1)
    return max(int(os.environ.get("CERASTES_JOBS", "1") or "1"), 1)


def lint_text(module, text: str, map_text: str | None, name: str) -> list[str]:
    """The problem lines of one Viper text under `module`; a lint that raises is a problem line of its own (never a silent clean file)."""
    try:
        return sorted(module.lint_vpr(text, map_text, name, name + ".map"))
    except Exception as err:  # noqa: BLE001 - the lint's crash is the finding
        return [f"{name}:0: lintcmp: the lint raised {type(err).__name__}: {str(err)[:200]}"]


def read_pair(path: str) -> tuple[str, str | None]:
    text = Path(path).read_text(errors="replace")
    mp = Path(path + ".map")
    return text, (mp.read_text(errors="replace") if mp.is_file() else None)


def _init_worker(base_spec: str, new_spec: str | None) -> None:
    _LOADED["base"] = load_lint(base_spec, "base")
    _LOADED["new"] = load_lint(new_spec, "new") if new_spec else None


def _judge(path: str) -> tuple[str, list[str], list[str]]:
    text, map_text = read_pair(path)
    base = lint_text(_LOADED["base"], text, map_text, path)
    return path, base, (lint_text(_LOADED["new"], text, map_text, path) if _LOADED["new"] is not None else base)


def corpus_files(corpus: str) -> list[str]:
    p = Path(corpus)
    if p.is_file():
        return [str(p)]
    return sorted(str(x) for x in p.rglob("*.vpr") if not x.name.startswith("._"))


_KEPT = re.compile(r"old\[|\bold\(")
_AMOUNT = re.compile(r"\bamt_\d+|perm\(|\bPerm\b|write|none <|< write|wildcard|/ [0-9]")
_GUARD = re.compile(r"offset_of\([^()]*\) < len\(block_of|!= null\) && \(offset_of|==> *\(*len\(member|\) ==> \(\(len\(")


def site_of(vpr_line: str) -> str:
    """The site a Viper line stands at, by its text: `kept-flag` (an `old` read), `amount` (a permission amount), `guard` (an offset or length guard), else `other`."""
    if _KEPT.search(vpr_line):
        return "kept-flag"
    if _AMOUNT.search(vpr_line):
        return "amount"
    if _GUARD.search(vpr_line):
        return "guard"
    return "other"


_PROBLEM = re.compile(r"(.*):([0-9]+): (.*)")


def classify(lines: list[str], cache: dict[str, list[str]]) -> collections.Counter:
    out: collections.Counter = collections.Counter()
    for line in lines:
        m = _PROBLEM.match(line)
        if not m:
            out["other"] += 1
            continue
        path, n = m.group(1), int(m.group(2))
        if path not in cache:
            try:
                cache[path] = Path(path).read_text(errors="replace").split("\n")
            except OSError:
                cache[path] = []
        src = cache[path]
        out[site_of(src[n - 1]) if 0 < n <= len(src) else "other"] += 1
    return out


def compare(base_lines: dict[str, list[str]], new_lines: dict[str, list[str]]) -> dict:
    """The comparison of two judgements (path -> problem lines): the set differences, the files newly refused and the files newly clean."""
    base_all = {x for v in base_lines.values() for x in v}
    new_all = {x for v in new_lines.values() for x in v}
    newly_files = sorted(p for p in new_lines if new_lines[p] and not base_lines.get(p))
    clean_files = sorted(p for p in base_lines if base_lines[p] and not new_lines.get(p))
    return {"new": sorted(new_all - base_all), "gone": sorted(base_all - new_all),
            "base": sorted(base_all), "now": sorted(new_all),
            "newly_refused_files": newly_files, "newly_clean_files": clean_files}


def run(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--base", required=True)
    parser.add_argument("--new", help="the lint to compare with; without it only the BASE lint judges (the reference problem lines, written by --out)")
    parser.add_argument("--jobs", type=int)
    parser.add_argument("--out")
    parser.add_argument("--skip", help="regular expression: paths that match are not judged")
    parser.add_argument("--strict-lines", action="store_true", help="a newly refused line in an already refused file fails too")
    parser.add_argument("corpora", nargs="+")
    args = parser.parse_args(argv)
    try:
        lint_path(args.base)
        if args.new:
            lint_path(args.new)
    except FileNotFoundError as err:
        print(f"lintcmp: {err}", file=sys.stderr)
        return 2
    skip = re.compile(args.skip) if args.skip else None
    jobs = job_count(args.jobs)
    worst = 0
    totals = collections.Counter()
    for index, corpus in enumerate(args.corpora):
        if not Path(corpus).exists():
            print(f"lintcmp: {corpus}: no such corpus", file=sys.stderr)
            return 2
        files = [f for f in corpus_files(corpus) if not (skip and skip.search(f))]
        base_lines: dict[str, list[str]] = {}
        new_lines: dict[str, list[str]] = {}
        if jobs > 1 and len(files) > 1:
            with multiprocessing.Pool(jobs, _init_worker, (args.base, args.new)) as pool:
                results = pool.map(_judge, files, chunksize=4)
        else:
            _init_worker(args.base, args.new)
            results = [_judge(f) for f in files]
        for path, b, n in results:
            base_lines[path] = b
            new_lines[path] = n
        diff = compare(base_lines, new_lines)
        gone_sites = classify(diff["gone"], {})
        print(f"corpus {corpus}: files {len(files)}; base {len(diff['base'])} problem lines, new {len(diff['now'])}; "
              f"new-not-in-base {len(diff['new'])}; gone {len(diff['gone'])} "
              f"({', '.join(f'{k} {v}' for k, v in sorted(gone_sites.items())) or 'none'}); "
              f"files newly refused {len(diff['newly_refused_files'])}; files newly clean {len(diff['newly_clean_files'])}")
        for p in diff["newly_refused_files"][:10]:
            print(f"    NEWLY REFUSED FILE {p}: {new_lines[p][0][:240]}")
        totals["files"] += len(files)
        totals["new"] += len(diff["new"])
        totals["gone"] += len(diff["gone"])
        totals["files_newly_refused"] += len(diff["newly_refused_files"])
        if args.out:
            stem = f"{args.out}.{index}"
            for suffix, lines in (("base", diff["base"]), ("new", diff["now"]), ("NEW", diff["new"]), ("GONE", diff["gone"])):
                Path(f"{stem}.{suffix}").write_text("".join(x + "\n" for x in lines))
        if diff["newly_refused_files"] or (args.strict_lines and diff["new"]):
            worst = 1
    print(f"lintcmp: TOTAL files {totals['files']}, newly refused files {totals['files_newly_refused']}, "
          f"new-not-in-base lines {totals['new']}, gone lines {totals['gone']}")
    return worst


if __name__ == "__main__":
    sys.exit(run())
