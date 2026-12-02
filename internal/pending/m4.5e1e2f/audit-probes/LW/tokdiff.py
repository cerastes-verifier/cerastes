#!/usr/bin/env python3
"""LW audit, item 8: for a unified diff (stdin) with -U0, pair each removed line with its added line in order within a hunk and report every pair whose
difference is not exactly one session token inside a string literal.  Prints each pair's (old token -> new token) and the counts."""
import sys, re, difflib, collections
hunks = []; cur = None
for l in sys.stdin.read().split("\n"):
    if l.startswith("@@"):
        cur = ([], [], l); hunks.append(cur)
    elif cur is not None and l.startswith("-") and not l.startswith("---"):
        cur[0].append(l[1:])
    elif cur is not None and l.startswith("+") and not l.startswith("+++"):
        cur[1].append(l[1:])
SESSION = re.compile(r"M\d+(?:\.\d+[a-z0-9]*)?|S\d+")
tokens = collections.Counter(); bad = []
def in_string(line, pos):
    # inside a C string literal at pos (count unescaped quotes before pos)
    q = 0; i = 0
    while i < pos:
        if line[i] == "\\": i += 2; continue
        if line[i] == '"': q += 1
        i += 1
    return q % 2 == 1
for old, new, h in hunks:
    if len(old) != len(new):
        bad.append(("UNEQUAL HUNK", h, old, new)); continue
    for a, b in zip(old, new):
        sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
        ops = [op for op in sm.get_opcodes() if op[0] != "equal"]
        # widen to whole tokens
        ta = re.findall(r"[A-Za-z0-9.]+|.", a); tb = re.findall(r"[A-Za-z0-9.]+|.", b)
        sm2 = difflib.SequenceMatcher(None, ta, tb, autojunk=False)
        diffs = [(ta[i1:i2], tb[j1:j2], i1) for tag, i1, i2, j1, j2 in sm2.get_opcodes() if tag != "equal"]
        ok = len(diffs) >= 1
        for x, y, i1 in diffs:
            xs, ys = "".join(x), "".join(y)
            pos = len("".join(ta[:i1]))
            if not (SESSION.fullmatch(xs) and SESSION.fullmatch(ys) and in_string(a, pos)):
                ok = False
            tokens[(xs, ys)] += 1
        if not ok:
            bad.append((h, a.strip()[:200], b.strip()[:200], diffs))
print("pairs:", sum(len(o) for o, _n, _h in hunks), "token changes:", dict(tokens))
print("NOT a lone session token in a string:", len(bad))
for x in bad[:30]:
    print(x)
