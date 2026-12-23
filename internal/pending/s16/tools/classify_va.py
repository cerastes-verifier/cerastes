#!/usr/bin/env python3
"""V-A's line rule (S16 plan section 1; record 0055 item 3, "Amended by S16"; T-A section 5).

usage: classify_va.py [options] --kinds <table> --dirs <base dir> <new dir>
                        every *.vpr of both that differs, and every file of a program the table names; a file only the
                        base has fails, a file only the new tree has is listed `new`
       classify_va.py [options] --expect <kind>[:<C>] <base.vpr> <new.vpr>
options: --list <file>   the listed programs (or self-test cases); a changed program outside it is printed `outside`
                         (not a failure if its lines meet the rule), a listed one that did not change is a failure
         --new-tests     the two trees hold lane A's new tests, the base one regenerated with the base binary: every
                         file of the base tree is compared and needs an entry, and V-A (1) and the uncarried and mixed
                         kinds are allowed
         --quiet

The table (S/lists/va-kinds.txt) gives each program the kind its CONTRACT asks for, filled by reading the contract,
never from the output: tab-separated `<program>  <kind>  <C>`, `#` starting a comment line.
  none       no implicit atom covers an output atom: the base drops no clause and nothing may change
  carried    every term of the cover carries the block: C names them all; no leak row changes; a bodied
             postcondition stays `true`, a bodiless one states `!C ==>` the clause
  mixed      some terms carry and some do not: C names exactly the carrying ones; the postcondition states `!C ==>`
             the clause, rows and the leak exemption stand under `G && !C`
  uncarried  no term carries: C is `-`; the clause as written, rows and exemption under `G`
C is a `||` of equalities (either order), written without the covering atom's null test, which may stand beside it.
A program compared without an entry fails.

Routing (record 0055 item 3, "The read of a covered place"; with --new-tests only): a fourth column names the CELL terms
of a cover that has structure leaf terms too.  The routed read `(COND ? <leaf chain> : res.<field>)` then stands under the
leaf terms' own condition: COND of the base is the cover's `||` tree, and the new COND is that tree with the named cell
disjuncts (their null tests aside) taken out, nothing else.  What is left must be leaf equalities
`res == loc(member(X, i), j)` only.  A program with a fourth column must have at least one such read; a routed read the
base and the new file treat differently, or any other difference, fails.

A dropped site of a method is a conjunct `(G) ==> true` of a base `ensures` line with G = `(!(Q == null))`.  A row may
name a routed site `(c ? x : d)` by its direct read d.  Rows are matched at any indentation (inside `if` and loops).
New and base have the same number of lines, the `.map` is identical, and each changed line is one of:
  * a return row (`assert ...`): its base line with each changed constant `false` of a guard replaced by
    `((G) && (!(C)))` (uncarried: by `(G)`), G and Q of a dropped site of that method (the line mentions Q);
  * with --new-tests only:
      - an `ensures` line with a dropped conjunct `(G) ==> true` replaced by an implication chain whose antecedents
        are G and, unless uncarried, `!(C)` once, and whose consequent holds Q's token and block-local clause, every
        `acc` of it whole (one argument);
      - the leak row `assert forperm t: Ref [t.tok] :: E`: `E` false replaced by, or else `(E) || (..)` extended by,
        `G && offset_of(Q) == 0 && t == loc(block_of(Q), (-1))`, with `!(C)` when mixed.
Every dropped site of a method with a body has a changed return row and, unless carried, a changed postcondition and
leak row; every dropped conjunct of a method without a body is changed.  No row under `false` may still mention a
changed site.
Exit status: 0 every file meets the rule, 1 one does not, 2 usage."""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from receiver_count import matching, strip_outer, top_split  # noqa: E402

DROPPED = " ==> true"
FALSE = re.compile(r"(?<![\w.])false(?![\w])")
LEAK = "assert forperm t: Ref [t.tok] :: "


def group_before(line, end):
    """the start of the balanced group that ends at line[end-1], or None"""
    if end == 0 or line[end - 1] != ")":
        return None
    depth = 0
    for i in range(end - 1, -1, -1):
        if line[i] == ")":
            depth += 1
        elif line[i] == "(":
            depth -= 1
            if depth == 0:
                return i
    return None


def site_of(guard):
    """Q of a guard `(!(Q == null))`, or None"""
    m = re.fullmatch(r"\(!\((.+) == null\)\)", guard)
    return m.group(1) if m and matching(guard, 2) == len(guard) - 2 else None


def dropped(line):
    """[(start, end, G, Q)] of the `(G) ==> true` conjuncts of a line, start at G's first character"""
    out = []
    for m in re.finditer(re.escape(DROPPED) + r"(?=\)|$)", line):
        start = group_before(line, m.start())
        if start is None:
            continue
        g = line[start:m.start()]
        q = site_of(g)
        if q is not None:
            out.append((start, m.end(), g, q))
    return out


def dnf(e):
    """e as a set of clauses (frozensets of atoms): `&&` distributed over `||`, nothing else rewritten"""
    s = strip_outer(e)
    parts = top_split(s, "||")
    if len(parts) > 1:
        return set().union(*(dnf(p) for p in parts))
    parts = top_split(s, "&&")
    if len(parts) == 1:
        return {frozenset([s])}
    out = {frozenset()}
    for p in parts:
        out = {a | b for a in out for b in dnf(p)}
    return out


def arguments_of(q):
    """q as it may stand as a function's argument: the emitter prints a routed read `(c ? x : d)` without its outer
    parentheses there (T-A's hand edits keep them)"""
    return dict.fromkeys((q, strip_outer(q)))


def direct_reads(q):
    """q, and for a routed read `(c ? x : d)` the reads of its last alternative d (the return rows read the site directly)"""
    out = [q]
    s = strip_outer(q)
    parts = top_split(s, "?")
    if len(parts) == 2:
        alternatives = top_split(parts[1], ":")
        if len(alternatives) == 2:
            out += direct_reads(alternatives[1].strip())
    return out


class Site:
    def __init__(self, g, q, root=None):
        self.g, self.q, self.root = g, q, root or q


class Expect:
    """the kind a program's contract asks for, the carrying terms C, and the cell terms that leave the routing"""

    KINDS = ("none", "carried", "mixed", "uncarried")

    def __init__(self, kind, c=None, route=None):
        if kind not in self.KINDS or (kind in ("carried", "mixed")) != (c not in (None, "", "-")):
            raise ValueError(f"bad expectation {kind!r} with C {c!r}: carried and mixed name C, none and uncarried "
                             "name none")
        self.kind = kind
        self.c = normal(c) if kind in ("carried", "mixed") else None
        self.route_text = route
        self.route = frozenset() if route in (None, "", "-") else frozenset(atom(a) for a in top_split(route, "||"))


def read_kinds(path):
    """{program: Expect} of the table"""
    out = {}
    for n, line in enumerate(Path(path).read_text().splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        cells = [c.strip() for c in line.split("\t")]
        if len(cells) not in (3, 4) or cells[0] in out:
            raise ValueError(f"{path}:{n}: want `<program> TAB <kind> TAB <C or ->[ TAB <cell terms>]`, each program once")
        out[cells[0]] = Expect(*cells[1:])
    return out


def methods_of(lines):
    """[(first, last+1, has body, {Q: Site} of the dropped conjuncts and their direct reads)]"""
    starts = [k for k, l in enumerate(lines) if l.startswith(("method ", "function ", "predicate "))]
    out = []
    for n, a in enumerate(starts):
        b = starts[n + 1] if n + 1 < len(starts) else len(lines)
        ensures = [l for l in lines[a:b] if l.startswith("  ensures ")]
        sites = {}
        for l in ensures:
            for _, _, g, q in dropped(l):
                sites[q] = Site(g, q)
                for d in direct_reads(q)[1:]:
                    sites.setdefault(d, Site(f"(!({d} == null))", d, q))
        out.append((a, b, "{" in lines[a:b], sites))
    return out


NULL_TEST = re.compile(r"!\(.+ == null\)$")


def atom(a):
    """an atom of C with the sides of an equality in one order"""
    sides = top_split(strip_outer(a), "==")
    return " == ".join(sorted(x.strip() for x in sides)) if len(sides) == 2 else strip_outer(a)


def normal(c):
    """C as a set of clauses without the covering atoms' null tests"""
    return frozenset(frozenset(atom(a) for a in clause if not NULL_TEST.match(a)) for clause in dnf(c))


LEAF = re.compile(r"loc\(member\(.+, \d+\), \d+\) == res$")


def equalities(node):
    """the atoms of a disjunct that are not null tests"""
    return [atom(a) for a in conjunction(node) if not NULL_TEST.match(a)]


def without_cells(node, cells):
    """the `||` tree without the disjuncts that are one of the cells: the text, or None when nothing is left"""
    s = strip_outer(node)
    parts = top_split(s, "||")
    if len(parts) == 1:
        found = equalities(node)
        return None if len(found) == 1 and found[0] in cells else node
    if len(parts) != 2:
        return node
    left, right = without_cells(parts[0], cells), without_cells(parts[1], cells)
    if left is None:
        return right
    if right is None:
        return left
    return node if (left, right) == (parts[0], parts[1]) else f"({left} || {right})"


def only_leaves(node):
    parts = top_split(strip_outer(node), "||")
    if len(parts) > 1:
        return all(only_leaves(p) for p in parts)
    found = equalities(node)
    if len(found) != 1:
        return False
    if len(top_split(found[0], "||")) > 1:
        return only_leaves(found[0])
    return LEAF.match(found[0]) is not None


def routed(line, cells):
    """the line with every routed read's condition reduced to its leaf terms (see the module text)"""
    out, i = [], 0
    while True:
        k = line.find(" ? ", i)
        if k < 0:
            break
        start = group_before(line, k)
        if start is None:
            out.append(line[i:k + 3])
            i = k + 3
            continue
        # a group inside an earlier rewritten part was already copied: conditions do not nest
        cond = line[start:k]
        new = without_cells(cond, cells)
        rest = line[k + 3:]
        chain = rest[:matching(line, group_start_of(line, start)) - k - 3] if group_start_of(line, start) is not None else ""
        alternatives = top_split(chain, ":")
        if start >= i and new not in (None, cond) and only_leaves(new) and len(alternatives) == 2 \
                and strip_outer(alternatives[0]).startswith("(res == loc(member(") \
                and re.match(r"res\.v_\w+$", alternatives[1].strip()):
            out.append(line[i:start] + new + " ? ")
        else:
            out.append(line[i:k + 3])
        i = k + 3
    out.append(line[i:])
    return "".join(out)


def group_start_of(line, start):
    """the `(` that opens the conditional whose condition begins at line[start]"""
    return start - 1 if start > 0 and line[start - 1] == "(" else None


def cover_ok(not_c, expect):
    """`not_c` is `(!(C))` with C the carrying terms the table names"""
    s = not_c.strip()
    if expect.c is None or not (s.startswith("(!(") and matching(s, 0) == len(s) - 1 and matching(s, 2) == len(s) - 2):
        return False
    return normal(s[3:-2]) == expect.c


def one_argument_accs(text):
    """every `acc(..)` of text has one argument: the whole permission"""
    for m in re.finditer(r"(?<![\w.])acc\(", text):
        inner = text[m.end():matching(text, m.end() - 1)]
        depth = 0
        for ch in inner:
            depth += {"(": 1, "[": 1, ")": -1, "]": -1}.get(ch, 0)
            if ch == "," and depth == 0:
                return False
    return True


def conjunction(e):
    parts = top_split(strip_outer(e), "&&")
    if len(parts) == 1:
        return [strip_outer(parts[0])]
    out = []
    for p in parts:
        out += conjunction(p)
    return out


def guard_ok(expr, site, expect):
    """the replacement of a `false` guard: ((G) && (!(C))), or G alone where no term carries"""
    if expect.kind == "uncarried":
        return "uncarried" if expr == site.g else None
    s = expr.strip()
    if not (s.startswith("(") and matching(s, 0) == len(s) - 1):
        return None
    parts = top_split(s[1:-1], "&&")
    if len(parts) == 2 and parts[0] == site.g and cover_ok(parts[1], expect):
        return "carried"
    return None


def guard_positions(line):
    """the positions of the constants `false` that stand where a guard stands"""
    out = []
    for m in FALSE.finditer(line):
        before, after = line[:m.start()], line[m.end():]
        if before.endswith(("assert ", "(", "&& ")) and after.startswith((" ==> ", " && ", ")")):
            out.append(m.start())
    return out


def row(base, new, sites, expect):
    """(kind of each replaced guard, [Q]) or None"""
    i = j = 0
    used = []
    for pos in guard_positions(base):
        if not new.startswith(base[i:pos], j):
            return None
        j += pos - i
        i = pos + len("false")
        if new.startswith("false", j):
            j += len("false")
            continue
        if j >= len(new) or new[j] != "(":
            return None
        end = matching(new, j)
        expr = new[j:end + 1]
        found = None
        for q, site in sites.items():
            if q in base and (kind := guard_ok(expr, site, expect)):
                found = (kind, q)
                break
        if found is None:
            return None
        used.append(found)
        j = end + 1
    if new[j:] != base[i:] or not used:
        return None
    return used


def clause_of(expr, site, expect):
    """R of `(G) ==> true` -> R: antecedents G and, unless uncarried, !(C); the consequent holds Q's clause, whole"""
    ants = []
    e = expr
    while True:
        parts = top_split(strip_outer(e), "==>")
        if len(parts) < 2:
            break
        ants.append(parts[0].strip())
        e = " ==> ".join(parts[1:])
    covers = [a for a in ants if a != site.g]
    if ants.count(site.g) != 1 or len(covers) != (0 if expect.kind == "uncarried" else 1) \
            or any(not cover_ok(c, expect) for c in covers):
        return None
    if not one_argument_accs(e) or not any(f"acc(loc(block_of({q}), (-1)).tok)" in e
                                           and f"acc(lvloc(block_of({q})).lv)" in e for q in arguments_of(site.q)):
        return None
    return "carried" if covers else "uncarried"


def postcondition(base, new, sites, expect):
    """(kind, [Q]) of an `ensures` line with a dropped conjunct given its clause"""
    found = dropped(base)
    i = j = 0
    used = []
    for start, end, g, q in found:
        if not new.startswith(base[i:start], j):
            return None
        j += start - i
        i = end
        if new.startswith(base[start:end], j):
            j += end - start
            continue
        # what stands for the conjunct: it ends where the base's rest begins
        rest = base[end:]
        cut = new.find(rest, j) if rest else len(new)
        while rest and cut != -1 and not balanced_text(new[j:cut]):
            cut = new.find(rest, cut + 1)
        if cut < 0:
            return None
        kind = clause_of(new[j:cut], sites[q], expect)
        if kind is None:
            return None
        used.append((kind, q))
        j = cut
    if new[j:] != base[i:] or not used:
        return None
    return used


def balanced_text(s):
    depth = 0
    for c in s:
        depth += {"(": 1, ")": -1}.get(c, 0)
        if depth < 0:
            return False
    return depth == 0


def leak_row(base, new, sites, expect):
    """[("leak", Q)] of the leak row with one more exemption; a carried cover adds none"""
    if expect.kind == "carried":
        return None
    indent = base[:len(base) - len(base.lstrip(" "))]
    if not (base.startswith(indent + LEAK) and new.startswith(indent + LEAK)):
        return None
    old, now = base[len(indent + LEAK):], new[len(indent + LEAK):]
    term = now
    if old != "false":
        parts = top_split(now, "||")
        if len(parts) != 2 or f"({old})" not in parts:
            return None
        term = parts[1] if parts[0] == f"({old})" else parts[0]
    parts = conjunction(term)
    for q, site in sites.items():
        # the row reads a routed site's pointer directly (`block_ptr_ret`) while its guard may be the routed one
        for a in [a for d in direct_reads(q) for a in arguments_of(d)]:
            want = [strip_outer(site.g), f"offset_of({a}) == 0", f"t == loc(block_of({a}), (-1))"]
            covers = [p for p in parts if p not in want]
            if all(w in parts for w in want) and len(covers) == (1 if expect.kind == "mixed" else 0) \
                    and all(cover_ok(f"({c})", expect) for c in covers) and len(parts) == len(want) + len(covers):
                return [("leak", q)]
    return None


def compare(base_text, new_text, expect, new_tests=False):
    """(changed lines, {kind: n}, problems) of one file against the kind its program's contract asks for"""
    base, new = base_text.splitlines(), new_text.splitlines()
    if len(base) != len(new):
        return 0, {}, [f"{len(base)} lines in the base, {len(new)} in the new file"]
    lines, kinds, problems = 0, {}, []
    if new_tests and expect.route:
        rewritten = [routed(l, expect.route) for l in base]
        n = sum(a != b for a, b in zip(base, rewritten))
        if n:
            lines += n
            kinds["routing"] = n
        else:
            problems.append("no routed read with the named cell term in the base, the table says routing")
        base = rewritten
    seen = set()
    any_site = False
    for a, b, body, sites in methods_of(base):
        any_site = any_site or bool(sites)
        changed = {"row": set(), "post": set(), "leak": set()}
        changed_reads = set()
        for k in range(a, b):
            seen.add(k)
            if base[k] == new[k]:
                continue
            got, where = None, None
            if sites and expect.kind != "none":
                if base[k].lstrip().startswith("assert "):
                    got, where = row(base[k], new[k], sites, expect), "row"
                    if got:
                        changed_reads.update(q for _, q in got)
                    elif new_tests:
                        got, where = leak_row(base[k], new[k], sites, expect), "leak"
                elif new_tests and base[k].startswith("  ensures "):
                    got, where = postcondition(base[k], new[k], sites, expect), "post"
            if got is None:
                problems.append(f"line {k + 1}: base {base[k].strip()[:200]} || new {new[k].strip()[:200]}")
                continue
            lines += 1
            changed[where].update(sites[q].root for _, q in got)
            for kind, _ in got:
                kind = "leak" if where == "leak" else kind
                kinds[kind] = kinds.get(kind, 0) + 1
        if body:
            for q in changed_reads:
                for k in range(a, b):
                    if new[k].lstrip().startswith("assert ") and guard_positions(new[k]) and q in new[k]:
                        problems.append(f"line {k + 1}: a row under `false` still names the site {q[:100]}: "
                                        f"{new[k].strip()[:160]}")
        if expect.kind == "none":
            if sites:
                problems.append(f"line {a + 1}: the base drops a clause here, the table says none")
            continue
        for root in sorted({site.root for site in sites.values()}):
            want = {"row": body, "post": not (body and expect.kind == "carried"),
                    "leak": body and expect.kind != "carried"}
            for where, wanted in want.items():
                if wanted != (root in changed[where]):
                    problems.append(f"line {a + 1}: the {where} of the site {root[:80]} "
                                    f"{'did not change' if wanted else 'changed'} ({expect.kind}, "
                                    f"{'a body' if body else 'no body'})")
    if expect.kind != "none" and not any_site:
        problems.append(f"the base drops no clause, the table says {expect.kind}")
    for k in range(len(base)):
        if k not in seen and base[k] != new[k]:
            problems.append(f"line {k + 1}: changed outside a method: {new[k].strip()[:200]}")
    return lines, kinds, problems


def program(rel):
    return re.sub(r"\.c(?:\+\+)?\w*\.vpr$", "", rel)


def map_problem(f, g):
    maps = [Path(str(x) + ".map") for x in (f, g)]
    if any(m.exists() for m in maps) and (
            not all(m.exists() for m in maps) or maps[0].read_bytes() != maps[1].read_bytes()):
        return "the .map differs"
    return None


def option(argv, name):
    """(value or None, argv without the option)"""
    if name not in argv:
        return None, argv
    i = argv.index(name)
    return argv[i + 1], argv[:i] + argv[i + 2:]


def main(argv):
    quiet = "--quiet" in argv
    new_tests = "--new-tests" in argv
    argv = [a for a in argv if a not in ("--quiet", "--new-tests")]
    list_file, argv = option(argv, "--list")
    kinds_file, argv = option(argv, "--kinds")
    one, argv = option(argv, "--expect")
    listed = None
    if list_file is not None:
        listed = {l.strip() for l in Path(list_file).read_text().splitlines() if l.strip()}
    added = []
    if len(argv) == 3 and argv[0] == "--dirs" and kinds_file is not None and one is None:
        table = read_kinds(kinds_file)
        base, new = Path(argv[1]), Path(argv[2])
        pairs = []
        for f in sorted(base.rglob("*.vpr")):
            rel = f.relative_to(base).as_posix()
            g = new / f.relative_to(base)
            if not g.exists():
                pairs.append((rel, f, None))
            elif new_tests or program(rel) in table or f.read_bytes() != g.read_bytes() or map_problem(f, g):
                pairs.append((rel, f, g))
        added = sorted(g.relative_to(new).as_posix() for g in new.rglob("*.vpr")
                       if not (base / g.relative_to(new)).exists())
    elif len(argv) == 2 and one is not None and kinds_file is None:
        table = {program(argv[1]): Expect(*one.split(":", 1))}
        pairs = [(argv[1], Path(argv[0]), Path(argv[1]))]
    else:
        print(__doc__, file=sys.stderr)
        return 2
    bad = total = compared_same = 0
    totals = {}
    changed_programs = set()
    for name, f, g in pairs:
        if g is None:
            print(f"FAIL {name}: only in the base")
            bad += 1
            continue
        if f.read_bytes() != g.read_bytes() or map_problem(f, g):
            changed_programs.add(program(name))
        else:
            compared_same += 1
        expect = table.get(program(name))
        if expect is None:
            print(f"FAIL {name}: no entry for {program(name)} in the table of kinds")
            bad += 1
            continue
        lines, kinds, problems = compare(f.read_text(), g.read_text(), expect, new_tests)
        if mp := map_problem(f, g):
            problems.append(mp)
        total += lines
        for kind, n in kinds.items():
            totals[kind] = totals.get(kind, 0) + n
        if problems:
            bad += 1
            print(f"FAIL {name} (expected {expect.kind})")
            for p in problems[:20]:
                print("    " + p)
        elif not quiet:
            print(f"ok   {name}: {expect.kind}, {lines} lines {dict(sorted(kinds.items()))}")
    for name in added:
        print(f"new  {name}")
    if listed is not None:
        for p in sorted(changed_programs - listed):
            print(f"outside {p}")
        for p in sorted(listed - changed_programs):
            print(f"FAIL unchanged {p}")
            bad += 1
        print(f"programs: {len(changed_programs)} changed, {len(listed)} listed, "
              f"{len(changed_programs - listed)} outside the list, {len(listed - changed_programs)} unchanged")
    print(f"{len(pairs)} file(s) compared ({compared_same} identical), {bad} failing, {len(added)} only new; "
          f"{total} changed lines {dict(sorted(totals.items()))}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
