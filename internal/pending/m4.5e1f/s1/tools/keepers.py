#!/usr/bin/env python3
"""keepers.py [<vpr dir> [<out file>]]: T-K's tool (record 0081 item 2; the predicate of S/t-k-predicate.md section 3).
From emitted Viper: which contracts keep a share (`f_*` methods and `fnptr_call_*` dispatchers), and the methods whose body
calls one (V-A's superset), with, for each, whether the method binds a range lend's amount from a first slot's `perm` (the
expected V-A).  Defaults: S/base/vpr, S/base/keepers.txt.  Read-only on the input.

A contract's `requires` cell triples are (receiver, field v_*/d_*, amount); a clause is guarded iff it starts `(` and the
matching `)` is followed by ` ==> `.  M keeps iff a `requires` triple with an `amt_` amount is guarded or not among the
unguarded `ensures` triples, or a triple with no amount (owns) is so and some `ensures` cell has an `out_` amount.
Two widenings are counted apart (narrowing them is a counsel question above 200 programs): a guarded pair (the same guard,
receiver, field and amount in a guarded `ensures`) kept anyway, and an `owns` given back as `reads`."""

from __future__ import annotations

import re
import sys
from pathlib import Path

S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1")
HEADER = re.compile(r"^method (\w+)\(")
CALL = re.compile(r"^\s*(?:[\w, ]+ := )?((?:f_|fnptr_call_)\w+)\(")
BINDING = re.compile(r"^\s*(\w+) := (.*)$")
FIRST_SLOT = re.compile(r"!\(\((?P<count>\w+) > 0\) && \(\(perm\((?P<f>.*?)\.v_(?P<t>\w+)\) == none\) \|\| "
                        r"\(perm\((?P=f)\.d_(?P=t)\) == none\)\)\)\)*$")
AMT = re.compile(r"\bamt_\d+\b")
OUT = re.compile(r"\bout_\d+\b")
FIELD = re.compile(r"^[vd]_\w+$")


def match_paren(s: str, i: int) -> int:
    """The index of the `)` matching the `(` at s[i]; -1 if none."""
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0:
                return j
    return -1


def guard_of(clause: str) -> str | None:
    if not clause.startswith("("):
        return None
    j = match_paren(clause, 0)
    if j >= 0 and clause.startswith(" ==> ", j + 1):
        return clause[: j + 1]
    return None


def top_split(s: str) -> list[str]:
    parts, depth, start = [], 0, 0
    for i, c in enumerate(s):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif c == "," and depth == 0:
            parts.append(s[start:i].strip())
            start = i + 1
    parts.append(s[start:].strip())
    return parts


def cell_accs(clause: str) -> list[tuple[str, str, str | None]]:
    """(receiver, field, amount) of every `acc(R.v_T|d_T, A?)` of the clause."""
    out = []
    for m in re.finditer(r"\bacc\(", clause):
        i = m.end() - 1
        j = match_paren(clause, i)
        if j < 0:
            sys.exit(f"keepers: unbalanced acc in: {clause[:200]}")
        args = top_split(clause[i + 1: j])
        if len(args) > 2:
            sys.exit(f"keepers: acc with {len(args)} arguments in: {clause[:200]}")
        recv, dot, field = args[0].rpartition(".")
        if not dot or not FIELD.match(field):
            continue
        out.append((recv, field, args[1] if len(args) == 2 else None))
    return out


class Method:
    def __init__(self, name: str) -> None:
        self.name = name
        self.requires: list[str] = []
        self.ensures: list[str] = []
        self.body: list[str] = []


def parse(path: Path) -> list[Method]:
    methods: list[Method] = []
    m: Method | None = None
    in_body = False
    for line in path.read_text().split("\n"):
        h = HEADER.match(line)
        if h:
            m = Method(h.group(1))
            methods.append(m)
            in_body = False
            continue
        if m is None:
            continue
        if not in_body:
            if line.startswith("  requires "):
                m.requires.append(line[len("  requires "):])
            elif line.startswith("  ensures "):
                m.ensures.append(line[len("  ensures "):])
            elif line == "{":
                in_body = True
            elif line and not line.startswith((" ", "//")):
                m = None
        else:
            if line == "}":
                m = None
                in_body = False
            else:
                m.body.append(line)
    return methods


def unpartnered(c: Method, pairs_partner: bool, owns_rule: bool) -> str | None:
    """The first `requires` cell acc that makes the contract keep a share under this variant, or None."""
    e_plain: set[tuple[str, str, str | None]] = set()
    e_guarded: set[tuple[str, str, str, str | None]] = set()
    has_out = False
    for cl in c.ensures:
        g = guard_of(cl)
        for t in cell_accs(cl):
            has_out = has_out or (t[2] is not None and OUT.search(t[2]) is not None)
            if g is None:
                e_plain.add(t)
            else:
                e_guarded.add((g, *t))
    for cl in c.requires:
        g = guard_of(cl)
        for t in cell_accs(cl):
            returned = (g is None and t in e_plain) or (pairs_partner and g is not None and (g, *t) in e_guarded)
            if returned:
                continue
            read = t[2] is not None and AMT.search(t[2]) is not None
            if read or (owns_rule and has_out and t[2] is None) or (owns_rule and has_out and t[2] == "write"):
                if t[2] is not None and not read and t[2] != "write":
                    sys.exit(f"keepers: an amount this tool does not know in {c.name}: {t[2]}")
                return f"{'guarded ' if g else ''}acc({t[0]}.{t[1]}{', ' + t[2] if t[2] else ''})"
            if t[2] is not None and not read and t[2] != "write":
                sys.exit(f"keepers: an amount this tool does not know in {c.name}: {t[2]}")
    return None


def first_slot_lend(m: Method) -> bool:
    """Whether a binding of the body takes `perm` of a first slot named by a first-slot row of the body."""
    firsts: set[tuple[str, str]] = set()
    for line in m.body:
        r = FIRST_SLOT.search(line)
        if r:
            firsts.add((r.group("f"), r.group("t")))
    if not firsts:
        return False
    for line in m.body:
        b = BINDING.match(line)
        if b:
            for f, t in firsts:
                if f"perm({f}.v_{t})" in b.group(2):
                    return True
    return False


VARIANTS = {"full": (False, True), "no_pairs": (True, True), "no_owns": (False, False), "neither": (True, False)}


def main() -> int:
    vpr = Path(sys.argv[1]) if len(sys.argv) > 1 else S / "base" / "vpr"
    out = Path(sys.argv[2]) if len(sys.argv) > 2 else S / "base" / "keepers.txt"
    files = sorted(vpr.rglob("*.vpr"))
    if not files:
        print(f"keepers: no .vpr under {vpr}", file=sys.stderr)
        return 2
    marked: dict[str, set[str]] = {v: set() for v in VARIANTS}
    rows: list[str] = []
    lend_files: set[str] = set()
    kept_contracts = 0
    n_listed = 0
    for f in files:
        rel = f.relative_to(vpr).as_posix()
        methods = parse(f)
        contracts = {m.name: m for m in methods
                     if m.name.startswith(("f_", "fnptr_call_")) and not m.name.endswith("__wf")}
        why: dict[str, dict[str, str | None]] = {}
        for name, c in contracts.items():
            why[name] = {v: unpartnered(c, *p) for v, p in VARIANTS.items()}
            kept_contracts += 1 if why[name]["full"] else 0
        for m in methods:
            if m.name.startswith("fnptr_call_"):
                continue
            callees: list[str] = []
            for line in m.body:
                c = CALL.match(line)
                if c and c.group(1) not in callees:
                    callees.append(c.group(1))
            keep = [c for c in callees if c in why and why[c]["full"]]
            for v in VARIANTS:
                if any(c in why and why[c][v] for c in callees):
                    marked[v].add(rel)
            if keep:
                lend = first_slot_lend(m)
                n_listed += 1
                if lend:
                    lend_files.add(rel)
                for c in keep:
                    rows.append(f"{rel}\t{m.name}\t{c}\t{why[c]['full']}\t{'range-lend' if lend else '-'}")

    def tests(s: set[str]) -> int:
        return len({re.sub(r"\.(c\d\d|c\+\+\d\d)\.vpr$", "", x) for x in s})

    full = marked["full"]
    only_pairs = full - marked["no_pairs"]
    only_owns = full - marked["no_owns"]
    either = (marked["no_pairs"] & marked["no_owns"]) - marked["neither"]
    summary = [
        f"# {len(files)} .vpr files read from {vpr}; {kept_contracts} keeping contracts",
        f"# marked programs (a method calls a keeping callee): {len(full)} files, {tests(full)} tests; listed methods {n_listed}",
        f"# marked ONLY because of a guarded pair: {len(only_pairs)} files, {tests(only_pairs)} tests",
        f"# marked ONLY because of an owns given back as reads: {len(only_owns)} files, {tests(only_owns)} tests",
        f"# marked only by the two widenings together: {len(either - only_pairs - only_owns)} files",
        f"# with both narrowed: {len(marked['neither'])} files, {tests(marked['neither'])} tests",
        f"# of the marked, with a first-slot range lend (the expected V-A): {len(lend_files)} files, {tests(lend_files)} tests",
    ]
    listing = ["# file\tmethod\tcallee\tunpartnered requires atom\trange-lend"] + rows
    lists = ["", "# V-A expected (files with a first-slot range lend)"] + sorted(lend_files)
    lists += ["", "# files marked only because of a guarded pair"] + sorted(only_pairs)
    lists += ["", "# files marked only because of owns given back as reads"] + sorted(only_owns)
    out.write_text("\n".join(summary + listing + lists) + "\n")
    print("\n".join(summary))
    print(f"written {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
