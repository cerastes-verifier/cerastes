#!/usr/bin/env python3
"""The `noreturn` attribute events with no IL entry, listed on their own, from the event logs.
usage: noreturn.py <evlog dir> <lane>.  The token at the event's position in the source tells whether the source wrote
the attribute or the front end did (a builtin's type string).  Prints by class (own, library, system)."""
import re, sys
from collections import Counter, defaultdict
from pathlib import Path
logs = Path(sys.argv[1]); lane = sys.argv[2].rstrip("/") + "/"
def bare(s):
    return s[2:-2] if len(s) > 4 and s.startswith("__") and s.endswith("__") else s
def rel(p):
    return p[len(lane):] if p.startswith(lane) else p
def cls(path, given):
    if given != "walk":
        return given
    p = rel(path)
    if p.startswith("third_party/vlibc/include/vlibc/") or "library_fixture" in p:
        return "library"
    if p.startswith("/") or p.startswith("include/"):
        return "system"
    return "own"
cache = {}
def source(path, line):
    p = Path(path if path.startswith("/") else lane + path)
    if not p.is_file() and not path.startswith("/"):
        # a probe program, verified in its own directory
        p = next(iter(sorted(Path(__file__).resolve().parents[1].glob("probes*/**/" + path))), p)
    if p not in cache:
        try:
            cache[p] = p.read_text(errors="replace").split("\n")
        except OSError:
            cache[p] = []
    return cache[p][line - 1] if 0 < line <= len(cache[p]) else ""
seen = defaultdict(set)   # (cls, kind, token) -> {(file, line, col, test)}
for f in sorted(logs.rglob("ev-*")):
    lines = [l.split("\t") for l in f.read_text(errors="replace").splitlines()]
    if not lines:
        continue
    head = lines[0]
    test = rel(head[1])
    cwd_probe = head[1]
    for e in lines[1:]:
        if e[0] != "E" or e[1] != "3" or bare(e[4]) not in ("noreturn", "_Noreturn") or e[13] == "1":
            continue
        path, line, col = e[5], int(e[6]), int(e[8])
        if not path.startswith("/") and not (Path(lane) / path).exists():
            path = str(Path(head[1]).parent / path) if head[1].startswith("/") else path
        text = source(path, line)
        at = text[col - 1:] if col > 0 else ""
        m = re.match(r"[A-Za-z_][A-Za-z0-9_]*|\[\[|.", at)
        token = m.group(0) if m else "(no text)"
        written = token in ("noreturn", "_Noreturn", "__noreturn__", "[[", "__attribute__", "__attribute", "__declspec")
        seen[(cls(e[5], e[12]), "written" if written else "not at an attribute", token)].add((rel(e[5]), line, col, test))
print("noreturn events without an IL entry, by class, what the source has there, and the token:")
for key, s in sorted(seen.items()):
    print(f"  {key}: {len({(a, b, c) for a, b, c, _ in s})} places, {len({t for *_, t in s})} files with runs")
for key, s in sorted(seen.items()):
    if key[0] == "system":
        print(f"== {key}: places")
        for x in sorted({(a, b, c) for a, b, c, _ in s})[:12]:
            print("    ", x, "|", source(x[0], x[1]).strip()[:150])
        continue
    print(f"== {key}:")
    for x in sorted(s):
        print("    ", x, "|", source(x[0], x[1]).strip()[:150])
