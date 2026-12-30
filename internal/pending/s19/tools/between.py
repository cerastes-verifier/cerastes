#!/usr/bin/env python3
"""between.py DIR... : in every .vpr, no call, inhale, exhale, fold, unfold, package, apply or field assignment stands
between the assignment of an `amt__<n>` / `mn__<n>` and the call that takes it (record 0086 item 1, question 2231).

A name is taken by the first later method call whose arguments mention it, or a local assigned from it.  Prints every
violation and every name no call takes, then the counts; exit 1 if any."""

from __future__ import annotations

import re
import sys
from pathlib import Path

METHOD = re.compile(r"^method ([A-Za-z_]\w*)\(", re.M)
CALL = re.compile(r"^\s*(?:[A-Za-z_]\w*(?:, [A-Za-z_]\w*)* := )?([A-Za-z_]\w*)\((.*)\)\s*(?://.*)?$")
ASSIGN = re.compile(r"^\s*([A-Za-z_]\w*) := (.*)$")
NAMED = re.compile(r"^\s*((?:amt__|mn__)\d+) := ")
WORD = re.compile(r"[A-Za-z_]\w*")
FIELD = re.compile(r"^\s*(?!assert |if |var )[^=]*\.[A-Za-z_]\w* := ")
PERM = re.compile(r"^\s*(?:inhale|exhale|fold|unfold|package|apply)\b")


def check(path: Path) -> tuple[int, list[str]]:
    text = path.read_text()
    if "amt__" not in text and "mn__" not in text:
        return 0, []
    methods = set(METHOD.findall(text))
    lines = text.split("\n")
    starts = [i for i, ln in enumerate(lines) if ln.startswith("method ")] + [len(lines)]
    names, problems = 0, []
    for a, b in zip(starts, starts[1:]):
        for i in range(a, b):
            m = NAMED.match(lines[i])
            if not m:
                continue
            names += 1
            held = {m.group(1)}
            between = None
            for j in range(i + 1, b):
                ln = lines[j]
                c = CALL.match(ln)
                if c and c.group(1) in methods:
                    if held & set(WORD.findall(c.group(2))):
                        break
                    between = between or j
                    continue
                if FIELD.match(ln) or PERM.match(ln):
                    between = between or j
                    continue
                v = ASSIGN.match(ln)
                if v and held & set(WORD.findall(v.group(2))):
                    held.add(v.group(1))
            else:
                problems.append(f"{path}:{i + 1}: {m.group(1)} is taken by no call")
                continue
            if between is not None:
                problems.append(f"{path}:{i + 1}: {m.group(1)}, line {between + 1}: {lines[between].strip()[:100]}")
    return names, problems


def main() -> int:
    files = [p for d in sys.argv[1:] for p in sorted(Path(d).rglob("*.vpr"))]
    names, bad, bad_files = 0, 0, 0
    for p in files:
        n, problems = check(p)
        names += n
        bad += len(problems)
        bad_files += bool(problems)
        for line in problems:
            print(line)
    print(f"between.py: {len(files)} .vpr files, {names} names, {bad} problems in {bad_files} files")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
