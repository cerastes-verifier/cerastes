#!/usr/bin/env python3
"""V-B's line rule (S11 plan section 1; record 0065 item 19b).

usage: nulltest_pairs.py [--quiet] <base.vpr> <new.vpr>
       nulltest_pairs.py [--quiet] --dirs <base dir> <new dir>     every *.vpr of both that differs; a file only
                                                                    the base has fails, a file only the new
                                                                    tree has (a new test) is listed

New and base have the same number of lines, and each changed line is its base line with `((O != null) ==> C)` in
place of one or more conjuncts `C = (block_of(X) != block_of(Y))` (an operand of `&&`), where O is the other root
of that conjunct: Y itself when Y is a root, or, when Y is the first slot of a part, the pointer that slot is taken
from (`loc(member(O, k), j)`, through the temporaries that hold it).  Never X's own root, never a conjunct the base
already null-tests, and nothing else differs (the `.map` is identical).  Anything else fails.
Exit status: 0 every file meets the rule, 1 one does not, 2 usage."""
import re
import sys
from pathlib import Path


def balanced(s, i):
    """index just past the parenthesis group that opens at s[i]"""
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j + 1
    raise ValueError("unbalanced: " + s[:100])


def conjuncts(line):
    """(start, end, X, Y) of every `(block_of(X) != block_of(Y))` that is an operand of `&&`, in order"""
    out = []
    for m in re.finditer(r"\(block_of\(", line):
        e1 = balanced(line, m.start() + 1 + len("block_of"))
        if not line.startswith(" != block_of(", e1):
            continue
        k = e1 + len(" != block_of")
        e2 = balanced(line, k)
        if not line.startswith(")", e2):
            continue
        before, after = line[:m.start()], line[e2 + 1:]
        if before.endswith("==> ") or not (before.endswith("&& ") or after.startswith(" &&")):
            continue
        out.append((m.start(), e2 + 1, line[m.start() + len("(block_of("):e1 - 1], line[k + 1:e2 - 1]))
    return out


def member_of(e):
    """(P, rest) when e is `loc(member(P, k), j)`, else None"""
    if not e.startswith("loc(member("):
        return None
    start = len("loc(member(")
    depth, j = 0, start
    while j < len(e):
        if e[j] == "(":
            depth += 1
        elif e[j] == ")":
            depth -= 1
        elif e[j] == "," and depth == 0:
            break
        j += 1
    return e[start:j]


DEF = re.compile(r"^\s*(t__\d+) := (.*)$")


def temps_of(lines):
    """temporary -> its one definition (None when it has two different ones)"""
    out = {}
    for l in lines:
        m = DEF.match(l)
        if m:
            name, e = m.groups()
            out[name] = e if out.get(name, e) == e else None
    return out


def roots(e, temps, seen=()):
    """the expressions that denote the root of `e`: e itself, a load's temporaries followed; a part's slot gives
    the root of the pointer it is taken from (and not the slot itself)"""
    if re.fullmatch(r"t__\d+", e):
        d = temps.get(e)
        if d is None or e in seen:
            return {e} if d is None and e not in temps else set()
        p = member_of(d)
        if p is not None:
            return roots(p, temps, (*seen, e))
        return {e, d}
    p = member_of(e)
    if p is not None:
        return roots(p, temps, seen)
    return {e}


def line_pair(base, new, temps):
    """[(X, Y, O)] for the conjuncts of the base line that the new line null-tests, or None"""
    i = j = 0
    changed = []
    for s, e, x, y in conjuncts(base):
        if not new.startswith(base[i:s], j):
            return None
        j += s - i
        c = base[s:e]
        if new.startswith(c, j):
            j += len(c)
        else:
            # ((O != null) ==> C)
            if not new.startswith("((", j):
                return None
            close = balanced(new, j + 1)
            m = re.match(r"\((.*) != null\)$", new[j + 1:close])
            if not m or not new.startswith(" ==> " + c + ")", close):
                return None
            o = m.group(1)
            if base[:s].endswith(" != null) ==> ") or o not in roots(y, temps) or o in roots(x, temps):
                return None
            changed.append((x, y, o))
            j = close + len(" ==> ") + len(c) + 1
        i = e
    if new[j:] != base[i:]:
        return None
    return changed or None


def compare(base_text, new_text):
    """(changed lines, conjuncts, problems)"""
    base, new = base_text.splitlines(), new_text.splitlines()
    if len(base) != len(new):
        return 0, [], [f"{len(base)} lines in the base, {len(new)} in the new file"]
    lines, all_changed, problems = 0, [], []
    method = []
    temps = {}
    methods = [0] + [k for k, l in enumerate(base) if l.startswith("method ")] + [len(base)]
    for a, b in zip(methods, methods[1:]):
        temps = temps_of(base[a:b])
        for k in range(a, b):
            if base[k] == new[k]:
                continue
            got = line_pair(base[k], new[k], temps)
            if got is None:
                problems.append(f"line {k + 1}: base {base[k].strip()[:200]} || new {new[k].strip()[:200]}")
            else:
                lines += 1
                all_changed += got
    return lines, all_changed, problems


def main(argv):
    quiet = "--quiet" in argv
    argv = [a for a in argv if a != "--quiet"]
    added = []
    if len(argv) == 3 and argv[0] == "--dirs":
        base, new = Path(argv[1]), Path(argv[2])
        pairs = []
        for f in sorted(base.rglob("*.vpr")):
            g = new / f.relative_to(base)
            maps = [Path(str(x) + ".map") for x in (f, g)]
            if not g.exists():
                pairs.append((f.relative_to(base).as_posix(), f, None))
            elif f.read_bytes() != g.read_bytes() or any(m.exists() for m in maps) and (
                    not all(m.exists() for m in maps) or maps[0].read_bytes() != maps[1].read_bytes()):
                pairs.append((f.relative_to(base).as_posix(), f, g))
        added = sorted(g.relative_to(new).as_posix() for g in new.rglob("*.vpr")
                       if not (base / g.relative_to(new)).exists())
    elif len(argv) == 2:
        pairs = [(argv[1], Path(argv[0]), Path(argv[1]))]
    else:
        print(__doc__, file=sys.stderr)
        return 2
    bad = total_lines = total = 0
    for name, f, g in pairs:
        if g is None:
            print(f"FAIL {name}: only in the base")
            bad += 1
            continue
        lines, changed, problems = compare(f.read_text(), g.read_text())
        maps = [Path(str(x) + ".map") for x in (f, g)]
        if any(m.exists() for m in maps) and (
                not all(m.exists() for m in maps) or maps[0].read_bytes() != maps[1].read_bytes()):
            problems.append("the .map differs")
        total_lines += lines
        total += len(changed)
        if problems:
            bad += 1
            print(f"FAIL {name}")
            for p in problems[:20]:
                print("    " + p)
        elif not quiet:
            roots_tested = sorted({o for _, _, o in changed})
            print(f"ok   {name}: {lines} lines, {len(changed)} conjuncts, O = {roots_tested}")
    for name in added:
        print(f"new  {name}")
    print(f"{len(pairs)} file(s) compared, {bad} failing, {len(added)} only new; {total_lines} changed lines, "
          f"{total} conjuncts")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
