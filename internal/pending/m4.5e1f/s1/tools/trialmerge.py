#!/usr/bin/env python3
"""trialmerge.py <commit> [<branch> ...]: merge <commit> against the tips of the named branches (default s15 and m5b) with
`git merge-tree --write-tree` (no ref, no index, no worktree changes) and list each conflict with its file, its enclosing
function (C++ by Allman braces, Python by indentation) and whether it lies INSIDE a function body (plan section 1 "Rules": a stop)
or at top level (an append point, noted for the merger).  Exit status 0: no conflict; 1: conflicts at top level only;
2: a conflict inside a function body; 3: usage or a git error."""

from __future__ import annotations

import re
import subprocess
import sys

W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f"
NOT_FUNCTIONS = re.compile(r"^\s*(if|for|while|switch|else|catch|do|struct|class|namespace|enum|union)\b")


def git(*args: str, ok: tuple[int, ...] = (0,)) -> subprocess.CompletedProcess:
    p = subprocess.run(["git", "-C", W, *args], capture_output=True, text=True)
    if p.returncode not in ok:
        sys.exit(f"trialmerge: git {' '.join(args)} failed ({p.returncode}): {p.stderr.strip()}")
    return p


def cpp_functions(lines: list[str]) -> list[tuple[int, int, str]]:
    """(open brace line, close brace line, name) of every function body, 0-based.  A body is a `{` alone on its line whose
    signature starts at the same indent and ends `)`, `const`, `noexcept` or `override` (Allman; lambdas and initializers are
    not counted)."""
    out = []
    for i, line in enumerate(lines):
        if line.strip() != "{":
            continue
        indent = len(line) - len(line.lstrip(" "))
        j = i - 1
        sig: list[str] = []
        start = None
        while j >= 0 and len(sig) < 12:
            raw = lines[j]
            s = raw.strip()
            if not s or (s.endswith((";", "{", "}")) or (s.endswith(":") and not s.endswith("::"))):
                break
            if not s.startswith("//"):
                sig.insert(0, s)
                if len(raw) - len(raw.lstrip(" ")) == indent:
                    start = j
                    break
                if len(raw) - len(raw.lstrip(" ")) < indent:
                    break
            j -= 1
        text = " ".join(sig)
        if start is None or "(" not in text or NOT_FUNCTIONS.match(text) or text.startswith("[") or "= [" in text:
            continue
        if not re.search(r"(\)|\bconst|\bnoexcept|\boverride)$", sig[-1]) and "->" not in sig[-1]:
            continue
        end = i + 1
        closer = " " * indent + "}"
        while end < len(lines) and lines[end].rstrip() != closer:
            end += 1
        name = re.findall(r"([A-Za-z_~][A-Za-z0-9_:~]*)\s*\(", text)
        out.append((i, end, name[0] if name else text[:60]))
    return out


def py_functions(lines: list[str]) -> list[tuple[int, int, str]]:
    out = []
    for i, line in enumerate(lines):
        m = re.match(r"^( *)(async def|def) (\w+)", line)
        if not m:
            continue
        indent = len(m.group(1))
        end = i + 1
        last = i
        while end < len(lines):
            s = lines[end]
            if s.strip() and not s.lstrip().startswith("#"):
                if len(s) - len(s.lstrip(" ")) <= indent and not s.lstrip().startswith((")", "]", "}")):
                    break
                last = end
            end += 1
        out.append((i, last + 1, m.group(3)))
    return out


def enclosing(path: str, lines: list[str], lo: int, hi: int) -> tuple[list[str], str]:
    """Names of the functions whose body holds any of the lines [lo, hi) (hi == lo: an insertion before line lo), and the
    last top-level statement or heading before lo."""
    if path.endswith((".cpp", ".h", ".inc", ".hpp", ".c")):
        fns = cpp_functions(lines)
    elif path.endswith(".py"):
        fns = py_functions(lines)
    else:
        fns = []
    if hi > lo:
        inside = [n for (a, b, n) in fns if lo < b and hi > a + 1]
    else:  # an insertion point: strictly between the opening line and the closing line
        inside = [n for (a, b, n) in fns if a < lo <= b - (1 if path.endswith(".py") else 0)]
    context = ""
    for i in range(min(lo, len(lines)) - 1, -1, -1):
        s = lines[i]
        if s and not s[0].isspace() and not s.startswith(("}", "{", "//")) and s.strip():
            context = s[:80]
            break
    return inside, context


def hunks(merged: list[str]):
    """Conflict hunks of a diff3-style merged file: (base-like start, base-like end) line numbers in the reconstruction
    that replaces every hunk by its base part, and the reconstruction."""
    recon: list[str] = []
    found = []
    i = 0
    while i < len(merged):
        if merged[i].startswith("<<<<<<<"):
            j = i + 1
            ours, base, theirs = [], [], []
            part = ours
            while j < len(merged) and not merged[j].startswith(">>>>>>>"):
                if merged[j].startswith("|||||||"):
                    part = base
                elif merged[j] == "=======":
                    part = theirs
                else:
                    part.append(merged[j])
                j += 1
            start = len(recon)
            recon.extend(base)
            found.append((start, len(recon), len(ours), len(theirs), i + 1))
            i = j + 1
            continue
        recon.append(merged[i])
        i += 1
    return found, recon


def main() -> int:
    if len(sys.argv) < 2:
        print(__doc__, file=sys.stderr)
        return 3
    commit = sys.argv[1]
    branches = sys.argv[2:] or ["s15", "m5b"]
    worst = 0
    ours = git("rev-parse", "--verify", commit + "^{commit}").stdout.strip()
    for br in branches:
        tip = git("rev-parse", "--verify", br + "^{commit}").stdout.strip()
        p = git("-c", "merge.conflictStyle=diff3", "merge-tree", "--write-tree", "--name-only", ours, tip, ok=(0, 1))
        head, _, messages = p.stdout.partition("\n\n")
        names = head.split("\n")
        tree = names[0]
        print(f"== {commit} ({ours[:10]}) against {br} ({tip[:10]}): " + ("clean" if p.returncode == 0 else "CONFLICTS"))
        if p.returncode == 0:
            continue
        worst = max(worst, 1)
        for path in sorted(set(x for x in names[1:] if x)):
            blob = git("show", f"{tree}:{path}", ok=(0, 128))
            if blob.returncode != 0:
                print(f"  {path}: conflict without a merged file (see the messages below)")
                worst = 2
                continue
            found, recon = hunks(blob.stdout.split("\n"))
            if not found:
                print(f"  {path}: conflict with no text hunk (rename, delete or mode; see the messages below)")
                worst = 2
                continue
            for lo, hi, n_ours, n_theirs, at in found:
                inside, context = enclosing(path, recon, lo, hi)
                if inside:
                    worst = 2
                    where = f"INSIDE function {' > '.join(inside)}"
                else:
                    where = f"top level, after `{context}`" if context else "top level"
                print(f"  {path}: merged line {at} (base lines {lo + 1}..{hi}, ours {n_ours}, theirs {n_theirs} lines): {where}")
        for m in messages.strip().split("\n"):
            if m.startswith("CONFLICT"):
                print(f"  {m}")
    print({0: "no conflict", 1: "conflicts at top level only (note them for the merger)",
           2: "STOP: a conflict inside a function body (or one this tool cannot place)"}[worst])
    return worst


if __name__ == "__main__":
    sys.exit(main())
