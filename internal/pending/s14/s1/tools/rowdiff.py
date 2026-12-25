#!/usr/bin/env python3
"""rowdiff.py <base vpr dir> <new vpr dir>: every .vpr/.map that both trees hold and that differs must differ by
record 0076 item 22's row replacements and by nothing else.  Prints the changed programs, the rows replaced, and
exits 1 on any other difference.  Files in one tree only are listed (they are other parts' flips and new tests).

Per method of a changed .vpr, each difference is one of:
  counted  `assert perm(Q(y)) >= write` and `assert x != y`  ->  the one counted row
  weak     `assert x != y`  ->  `assert (x != y) || (x == null)`   (two different predicates)
  leak     `assert perm(Q(x)) <= write`  ->  `assert perm(Q(x)) <= ((a == b) ? (2 * write) : write)`
The position map must be the old one but for the lines these rows stand on (renumbered for the removed pair row).
"""
import collections
import difflib
import os
import re
import sys

base, new = sys.argv[1], sys.argv[2]


def tree(d):
    out = set()
    for root, _, files in os.walk(d):
        for f in files:
            if f.endswith(".vpr") or f.endswith(".vpr.map"):
                out.add(os.path.relpath(os.path.join(root, f), d))
    return out


def split_at_top(s, op):
    """Split `(A) op (B)` or `A op B` at its one top-level `op`; None when there is not exactly one."""
    depth = 0
    hits = []
    for i, c in enumerate(s):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and s.startswith(" " + op + " ", i):
            hits.append(i)
    if len(hits) != 1:
        return None
    return s[: hits[0]], s[hits[0] + len(op) + 2 :]


def unparen(s):
    if not (s.startswith("(") and s.endswith(")")):
        return None
    depth = 0
    for i, c in enumerate(s):
        depth += c == "("
        depth -= c == ")"
        if depth == 0 and i != len(s) - 1:
            return None
    return s[1:-1]


def parse_counted(body):
    """`((x != y) || (x == null)) && (perm(Q) >= ((x == y) ? (2 * write) : write))` -> (x, y, Q)."""
    parts = split_at_top(body, "&&")
    if not parts:
        return None
    left, right = unparen(parts[0]), unparen(parts[1])
    if left is None or right is None:
        return None
    w = parse_weak(left)
    if not w:
        return None
    x, y = w
    m = split_at_top(right, ">=")
    if not m or m[1] != f"(({x} == {y}) ? (2 * write) : write)":
        return None
    return x, y, m[0]


def parse_weak(body):
    """`(x != y) || (x == null)` -> (x, y)."""
    parts = split_at_top(body, "||")
    if not parts:
        return None
    ne, isnull = unparen(parts[0]), unparen(parts[1])
    if ne is None or isnull is None:
        return None
    pair = split_at_top(ne, "!=")
    if not pair or isnull != f"{pair[0]} == null":
        return None
    return pair


def methods_of(lines):
    name, out = "", []
    for line in lines:
        m = re.match(r"(?:method|predicate|function) (\w+)", line)
        if m:
            name = m.group(1)
        out.append(name)
    return out


def map_rows(path):
    rows = collections.defaultdict(list)
    head = []
    with open(path) as f:
        for line in f.read().split("\n"):
            fields = line.split("\t")
            if len(fields) < 7:
                head.append(line)
                continue
            rows[int(fields[0])].append(tuple(fields[1:]))
    return head, rows


def check(rel):
    """The list of (kind, method, row) of the replacements in `rel`; raises ValueError on anything else."""
    old = open(os.path.join(base, rel)).read().split("\n")
    cur = open(os.path.join(new, rel)).read().split("\n")
    om, nm = methods_of(old), methods_of(cur)
    ops = difflib.SequenceMatcher(None, old, cur, autojunk=False).get_opcodes()
    removed, added, same = {}, {}, {}
    for tag, i1, i2, j1, j2 in ops:
        if tag == "equal":
            for k in range(i2 - i1):
                same[i1 + k + 1] = j1 + k + 1
            continue
        for i in range(i1, i2):
            removed[i] = (om[i], old[i])
        for j in range(j1, j2):
            added[j] = (nm[j], cur[j])
    free = dict(removed)
    # a self-test file's `// expect:` header names .vpr lines, which the removed pair row moves: the same header but for the line numbers
    numbered = lambda s: re.sub(r"@ L\d+", "@ L#", s)
    for j in sorted(added):
        if added[j][1].startswith("// expect:"):
            for i in sorted(free):
                if numbered(free[i][1]) == numbered(added[j][1]):
                    del free[i]
                    del added[j]
                    break

    def take(method, text):
        for i in sorted(free):
            if free[i] == (method, text):
                del free[i]
                return i
        raise ValueError(f"{rel}: in {method}, no removed line `{text.strip()}` for an added one")

    found, changed = [], []
    for j in sorted(added):
        method, line = added[j]
        indent = line[: len(line) - len(line.lstrip())]
        body = line.lstrip()
        if not body.startswith("assert "):
            raise ValueError(f"{rel}: added line that is no assert: {body}")
        body = body[len("assert ") :]
        counted, weak = parse_counted(body), parse_weak(body)
        leak = re.fullmatch(r"(perm\(P_\w+\(.*\)\)) <= \(\((.*)\) \? \(2 \* write\) : write\)", body)
        if counted:
            x, y, perm = counted
            if not perm.startswith("perm(P_") or not perm.endswith(f"({y}))"):
                raise ValueError(f"{rel}: counted row whose permission is not over the later pointer: {body}")
            held = take(method, f"{indent}assert {perm} >= write")
            pair = take(method, f"{indent}assert {x} != {y}")
            changed.append(("counted", held, pair, j))
        elif weak:
            pair = take(method, f"{indent}assert {weak[0]} != {weak[1]}")
            changed.append(("weak", pair, None, j))
        elif leak:
            bound = take(method, f"{indent}assert {leak.group(1)} <= write")
            changed.append(("leak", bound, None, j))
        else:
            raise ValueError(f"{rel}: added line of no item 22 shape: {body}")
        found.append((changed[-1][0], method, body))
    if free:
        raise ValueError(f"{rel}: removed lines with no replacement: {[v[1].strip() for v in free.values()][:4]}")

    ohead, orows = map_rows(os.path.join(base, rel + ".map"))
    nhead, nrows = map_rows(os.path.join(new, rel + ".map"))
    drop = lambda h: [x for x in h if not x.startswith("# run-id")]
    if drop(ohead) != drop(nhead):
        raise ValueError(f"{rel}.map: header differs")
    used_old, used_new = set(), set()
    for kind, first, second, j in changed:
        a, n = orows.get(first + 1, []), nrows.get(j + 1, [])
        if len(a) != 1 or len(n) != 1:
            raise ValueError(f"{rel}.map: not one row at a replaced line ({kind})")
        a, n = a[0], n[0]
        # id, category, file, line, column are the old row's; then the message, then the note
        if a[:5] != n[:5] or a[6:] != n[6:]:
            raise ValueError(f"{rel}.map: {kind} row moved: {a} -> {n}")
        if kind == "counted":
            if "held once each (twice when both are for the same empty object)" not in n[5]:
                raise ValueError(f"{rel}.map: counted row's message: {n[5]}")
            p = orows.get(second + 1, [])
            if len(p) != 1 or p[0][1] != "permission" or "may be" not in p[0][5]:
                raise ValueError(f"{rel}.map: the removed pair row is not a pair row: {p}")
            used_old.add(second + 1)
        elif kind == "weak":
            if a[5] != n[5]:
                raise ValueError(f"{rel}.map: weak row's message changed: {a[5]} -> {n[5]}")
        elif kind == "leak":
            if a[1] != "leak" or "than its `ensures` hands back (twice when" not in n[5]:
                raise ValueError(f"{rel}.map: leak row's message: {n[5]}")
        used_old.add(first + 1)
        used_new.add(j + 1)
    for o, rows in orows.items():
        if o in used_old:
            continue
        if o not in same or nrows.get(same[o]) != rows:
            raise ValueError(f"{rel}.map: an untouched row differs at old line {o}: {rows} / {nrows.get(same.get(o))}")
    rest = set(nrows) - used_new - {same[o] for o in orows if o in same}
    if rest:
        raise ValueError(f"{rel}.map: rows with no old row at new lines {sorted(rest)[:5]}")
    return found


bt, nt = tree(base), tree(new)
only_base, only_new = sorted(bt - nt), sorted(nt - bt)
bad, changed, kinds = [], {}, collections.Counter()
for rel in sorted(x for x in bt & nt if x.endswith(".vpr")):
    if all(open(os.path.join(base, f), "rb").read() == open(os.path.join(new, f), "rb").read() for f in (rel, rel + ".map")):
        continue
    try:
        changed[rel] = check(rel)
        kinds.update(k for k, _, _ in changed[rel])
    except ValueError as e:
        bad.append(str(e))
programs = sorted({re.sub(r"\.(c23|c\+\+20)\.vpr$", "", r) for r in changed})
print(f"compared {len([x for x in bt & nt if x.endswith('.vpr')])} .vpr files; only in base: {len(only_base)}, only in new: {len(only_new)}")
for x in only_base:
    print("  only base:", x)
for x in only_new:
    print("  only new:", x)
print(f"changed by item 22: {len(changed)} .vpr files of {len(programs)} programs; rows: {dict(kinds)}")
for p in programs:
    print("  ", p)
print(f"NOT item 22: {len(bad)}")
for b in bad:
    print("  ", b)
sys.exit(1 if bad else 0)
