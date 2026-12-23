#!/usr/bin/env python3
"""V-B's line rule (S16 plan section 1; record 0065 item 19d).

usage: recvtest_pairs.py [--quiet] <base.vpr> <new.vpr>
       recvtest_pairs.py [--quiet] [--list <list file>] --dirs <base dir> <new dir>
                        every *.vpr of both that differs; a file only the base has fails, a file only the new tree
                        has (a new test) is listed; with --list, a changed program outside the list is printed as
                        `outside` (not a failure), a program of the list that did not change as `unchanged`

New and base have the same number of lines, the `.map` is identical, and each changed line is its base line with
`((O != null) ==> C)` in place of one or more conjuncts `C = (X != Y)` of two receivers.  Y is the other place's
receiver and O its root:
  * Y a plain name (`p_q__1`, `v_s__1`, `eb_1`, `lb_3__0`, `hb_v_..`): O is Y itself;
  * Y a chain `loc(member(O, k), 0)`, `member` nested as deep as it goes: O is the innermost first argument, which
    must be a plain name; a temporary that only holds such a chain is followed (one definition only).
C is an operand of `&&`, or the whole guard: the antecedent of an implication or the condition of a `?:`.
Refused: a global Y (`loc(GB_g__0(), 0)`, or its member), an O that is not Y's root (X's own root, any other
variable), a conjunct already after `==>` (null-tested in the base, or a consequent), and any other difference.
Exit status: 0 every file meets the rule, 1 one does not, 2 usage."""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from receiver_count import is_reference, matching, temporaries, top_split  # noqa: E402

ROOT_NAME = re.compile(r"^(?:p|v|eb|lb|hb)_\w+$")
GLOBAL = re.compile(r"^GB_\w+\(\)$")


def arguments(e):
    """the arguments of `f(a, b)`"""
    inner = e[e.index("(") + 1:-1]
    out, depth, start = [], 0, 0
    for i, c in enumerate(inner):
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == "," and depth == 0:
            out.append(inner[start:i].strip())
            start = i + 1
    out.append(inner[start:].strip())
    return out


def is_call(e, name):
    return e.startswith(name + "(") and matching(e, len(name)) == len(e) - 1


def root_of(e, temps, seen=()):
    """the root variable of a receiver Y, or None when Y has no form this rule names (a global is None)"""
    if e in temps:
        if e in seen:
            return None
        return root_of(temps[e], temps, seen + (e,))
    if is_call(e, "loc"):
        args = arguments(e)
        if len(args) != 2 or args[1] != "0":
            return None
        inner = temps.get(args[0], args[0])
        if not is_call(inner, "member"):
            return None
        while is_call(inner, "member"):
            m = arguments(inner)
            if len(m) != 2 or not m[1].isdigit():
                return None
            inner = temps.get(m[0], m[0])
            if is_call(inner, "loc"):
                a = arguments(inner)
                if len(a) != 2 or a[1] != "0":
                    return None
                inner = temps.get(a[0], a[0])
        return inner if ROOT_NAME.match(inner) else None
    return e if ROOT_NAME.match(e) else None


def candidates(line):
    """(start, end, A, B) of every `(A != B)` of two references that is a conjunct or a whole antecedent, in order"""
    out = []
    for i, c in enumerate(line):
        if c != "(":
            continue
        j = matching(line, i)
        sides = top_split(line[i + 1:j], "!=")
        if len(sides) != 2:
            continue
        a, b = (s.strip() for s in sides)
        if not (is_reference(a) and is_reference(b)):
            continue
        before, after = line[:i], line[j + 1:]
        operand = before.endswith("&& ") or after.startswith(" &&")
        antecedent = after.startswith((" ==> ", " ? ")) and re.search(r"(?:^\s*(?:invariant|assert) |\()$", before) is not None
        if operand or antecedent:
            out.append((i, j + 1, a, b))
    return out


def line_pair(base, new, temps):
    """[(X, Y, O)] for the conjuncts of the base line that the new line null-tests, or None"""
    i = j = 0
    changed = []
    for s, e, x, y in candidates(base):
        if s < i or not new.startswith(base[i:s], j):
            return None
        j += s - i
        c = base[s:e]
        if new.startswith(c, j):
            j += len(c)
        else:
            o = root_of(y, temps)
            if o is None or o == root_of(x, temps) or base[:s].endswith("==> "):
                return None
            wrapped = f"(({o} != null) ==> {c})"
            if not new.startswith(wrapped, j):
                return None
            changed.append((x, y, o))
            j += len(wrapped)
        i = e
    if new[j:] != base[i:]:
        return None
    return changed or None


def compare(base_text, new_text):
    """(changed lines, conjuncts, problems, line kinds)"""
    base, new = base_text.splitlines(), new_text.splitlines()
    if len(base) != len(new):
        return 0, [], [f"{len(base)} lines in the base, {len(new)} in the new file"], {}
    lines, all_changed, problems, kinds = 0, [], [], {}
    starts = [0] + [k for k, l in enumerate(base) if l.startswith("method ")] + [len(base)]
    for a, b in zip(starts, starts[1:]):
        temps = temporaries(base[a:b])
        for k in range(a, b):
            if base[k] == new[k]:
                continue
            got = line_pair(base[k], new[k], temps)
            if got is None:
                problems.append(f"line {k + 1}: base {base[k].strip()[:200]} || new {new[k].strip()[:200]}")
            else:
                lines += 1
                all_changed += got
                kind = base[k].split()[0]
                kinds[kind] = kinds.get(kind, 0) + 1
    return lines, all_changed, problems, kinds


def program(rel):
    return re.sub(r"\.c(?:\+\+)?\w*\.vpr$", "", rel)


def map_problem(f, g):
    maps = [Path(str(x) + ".map") for x in (f, g)]
    if any(m.exists() for m in maps) and (
            not all(m.exists() for m in maps) or maps[0].read_bytes() != maps[1].read_bytes()):
        return "the .map differs"
    return None


def main(argv):
    quiet = "--quiet" in argv
    argv = [a for a in argv if a != "--quiet"]
    listed = None
    if "--list" in argv:
        i = argv.index("--list")
        listed = {l.strip() for l in Path(argv[i + 1]).read_text().splitlines() if l.strip()}
        argv = argv[:i] + argv[i + 2:]
    added = []
    if len(argv) == 3 and argv[0] == "--dirs":
        base, new = Path(argv[1]), Path(argv[2])
        pairs = []
        for f in sorted(base.rglob("*.vpr")):
            g = new / f.relative_to(base)
            if not g.exists():
                pairs.append((f.relative_to(base).as_posix(), f, None))
            elif f.read_bytes() != g.read_bytes() or map_problem(f, g):
                pairs.append((f.relative_to(base).as_posix(), f, g))
        added = sorted(g.relative_to(new).as_posix() for g in new.rglob("*.vpr")
                       if not (base / g.relative_to(new)).exists())
    elif len(argv) == 2:
        pairs = [(argv[1], Path(argv[0]), Path(argv[1]))]
    else:
        print(__doc__, file=sys.stderr)
        return 2
    bad = total_lines = total = 0
    kinds = {}
    changed_programs = set()
    for name, f, g in pairs:
        if g is None:
            print(f"FAIL {name}: only in the base")
            bad += 1
            continue
        changed_programs.add(program(name))
        lines, changed, problems, k = compare(f.read_text(), g.read_text())
        if mp := map_problem(f, g):
            problems.append(mp)
        total_lines += lines
        total += len(changed)
        for kind, n in k.items():
            kinds[kind] = kinds.get(kind, 0) + n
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
    if listed is not None:
        for p in sorted(changed_programs - listed):
            print(f"outside {p}")
        for p in sorted(listed - changed_programs):
            print(f"unchanged {p}")
        print(f"programs: {len(changed_programs)} changed, {len(listed)} listed, "
              f"{len(changed_programs - listed)} outside the list, {len(listed - changed_programs)} unchanged")
    print(f"{len(pairs)} file(s) compared, {bad} failing, {len(added)} only new; {total_lines} changed lines "
          f"{dict(sorted(kinds.items()))}, {total} conjuncts")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
