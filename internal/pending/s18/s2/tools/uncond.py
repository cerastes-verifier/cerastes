#!/usr/bin/env python3
"""uncond.py <base> <new> [-v]: the inverse of record 0073 item 19.  Takes the condition C out of every chain guard of <new> and requires the text of
<base> byte for byte, maps too.  <base> and <new> are regeneration trees (scripts/regen_vpr.py --out); checkout paths are normalized as cmpvpr.py does.
A chain guard is `if (... (r != null) && (perm(V1) > none) && ... && (perm(PL_...(..)) >= write)) {`; with item 19 its first conjunct r != null is
`C && (r != null)`.  Nothing else is transformed, so any other difference fails.  `uncond.py --selftest` runs the built-in cases.
Exit 0: every changed .vpr file is its base file with conditions taken out, no map differs, no file only in <base>.  Files only in <new> (new tests)
are listed, not judged."""
import re
import sys
from pathlib import Path

ROOTS = re.compile(r"/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/s18/(build/s18/s2/[A-Za-z0-9_.-]+-wt/)?")
ROOT_TEST = re.compile(r"[vp]_[A-Za-z0-9_$]+ != null")


def split_and(e):
    """(left, right) of the `&&` at depth 0 of `e`, the operands as written; None when there is none."""
    depth = 0
    for i, ch in enumerate(e):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif depth == 0 and e.startswith(" && ", i):
            return e[:i], e[i + 4:]
    return None


def strip(g):
    """`g` without the one pair of parentheses that wraps all of it."""
    if not (g.startswith("(") and g.endswith(")")):
        return g
    depth = 0
    for i, ch in enumerate(g):
        depth += (ch == "(") - (ch == ")")
        if depth == 0:
            return g[1:-1] if i == len(g) - 1 else g
    return g


def uncondition(line):
    """(the line without C, C) for a chain guard with a condition, else (the line, None)."""
    body = line.rstrip("\n")
    lead = body[: len(body) - len(body.lstrip(" "))]
    s = body[len(lead):]
    if not (s.startswith("if (") and s.endswith(") {")):
        return line, None
    spine = []
    e = s[4:-3]
    while (parts := split_and(e)) is not None:
        spine.append(parts)
        e = strip(parts[0])
    if not spine or not strip(spine[0][1]).startswith("perm(PL_") or not strip(spine[0][1]).endswith(" >= write"):
        return line, None
    perms = [i for i, (_, r) in enumerate(spine) if strip(r).startswith("perm(")]
    k = perms[-1]  # the deepest node whose right operand reads a permission: a chain's `perm(V1) > none`
    if not strip(spine[k][1]).endswith(" > none"):
        return line, None
    inner = split_and(strip(spine[k][0]))
    if inner is None or not ROOT_TEST.fullmatch(strip(inner[1])):
        return line, None
    cond = strip(inner[0])
    text = f"{inner[1]} && {spine[k][1]}"
    for _, right in reversed(spine[:k]):
        text = f"({text}) && {right}"
    return f"{lead}if ({text}) {{" + line[len(body):], cond


def read(p):
    return ROOTS.sub("W/", p.read_text(encoding="utf-8"))


def judge(base_text, new_text):
    """(the conditions taken out, whether the result is the base text)."""
    conds = []
    out = []
    for line in new_text.splitlines(keepends=True):
        got, c = uncondition(line)
        out.append(got)
        if c is not None:
            conds.append(c)
    return conds, "".join(out) == base_text


def compare(base, new, verbose):
    meta = {"MANIFEST", ".regen.lock"}
    fb = {str(p.relative_to(base)) for p in base.rglob("*") if p.is_file() and p.name not in meta}
    fn = {str(p.relative_to(new)) for p in new.rglob("*") if p.is_file() and p.name not in meta}
    changed, bad, guards = [], [], 0
    for f in sorted(fb & fn):
        a, b = read(base / f), read(new / f)
        if a == b:
            continue
        if not f.endswith(".vpr"):
            bad.append((f, "differs and is no .vpr file"))
            continue
        conds, same = judge(a, b)
        guards += len(conds)
        changed.append((f, conds))
        if not same:
            bad.append((f, "differs from the base after the conditions are taken out"))
        elif not conds:
            bad.append((f, "differs and no condition was found"))
    bad += [(f, "only in the base") for f in sorted(fb - fn)]
    only_new = sorted(fn - fb)
    print(f"compared {len(fb & fn)}, changed {len(changed)}, guards with a condition {guards}, only new {len(only_new)}, failures {len(bad)}")
    for f, conds in changed:
        print(f"  CHANGED {f}: {len(conds)}" + ("".join(f"\n      {c}" for c in conds) if verbose else ""))
    for f in only_new[:40]:
        print(f"  ONLY NEW {f}")
    for f, why in bad:
        print(f"  FAIL {f}: {why}")
    return 1 if bad else 0


def selftest():
    chain = "(perm(c) > none)) && (c != null)) && (perm(d) == none)) && (perm(PL_node__0(c)) >= write)) {\n"
    plain = "  if (((((v_n__2 != null) && " + chain

    def guarded(c):
        return "  if ((((((" + c + ") && (v_n__2 != null)) && " + chain

    var = "  if (((v_n__2 != null) && (perm(c) == none)) && (perm(PL_node__0(v_n__2)) >= write)) {\n"
    cases = [
        ("one conjunct", guarded("v_have__1 != 0"), plain, "v_have__1 != 0"),
        ("a conjunction", guarded("(v_a__1 != 0) && (v_b__3 != 0)"), plain, "(v_a__1 != 0) && (v_b__3 != 0)"),
        ("a disjunction and a negation", guarded("(!(v_a__1 != 0)) || v_b__3"), plain, "(!(v_a__1 != 0)) || v_b__3"),
        ("a pointer flag", guarded("v_o__0 != null"), plain, "v_o__0 != null"),
        ("no condition", plain, plain, None),
        ("a variable's own step", var, var, None),
        ("a user's if", "  if ((v_a__1 != 0) && (v_n__2 != null)) {\n", "  if ((v_a__1 != 0) && (v_n__2 != null)) {\n", None),
    ]
    failed = 0
    for name, new, want, cond in cases:
        got, c = uncondition(new)
        if got != want or c != cond:
            failed += 1
            print(f"FAIL {name}: {got!r} {c!r}")
    # a second difference beside the condition must not pass
    for name, base, new, want in (("the same but the condition", plain, guarded("v_have__1 != 0"), True),
                                  ("another difference", "x := 1\n" + plain, "x := 2\n" + guarded("v_have__1 != 0"), False),
                                  ("a condition behind the root test", plain,
                                   "  if ((((((v_n__2 != null) && (v_have__1 != 0)) && " + chain, False)):
        if judge(base, new)[1] != want:
            failed += 1
            print(f"FAIL {name}")
    print(f"selftest: {len(cases) + 3} cases, {failed} failed")
    return 1 if failed else 0


def main(argv):
    if argv == ["--selftest"]:
        return selftest()
    verbose = "-v" in argv
    args = [a for a in argv if a != "-v"]
    if len(args) != 2 or not all(Path(a).is_dir() for a in args):
        print(__doc__)
        return 2
    return compare(Path(args[0]), Path(args[1]), verbose)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
