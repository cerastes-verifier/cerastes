#!/usr/bin/env python3
"""S11 lint battery (plan table T-L): one-edit mutants of a `.vpr` with cell places of pointer locals (record 0065 item 19a)
and null-tested token-place disjointnesses (19b), then the lint over them.

usage: lint_battery.py --out DIR [--scripts W/scripts] [--map-from NEW.vpr=BASE.vpr ...] [--no-token-check]
                       [--no-lint] FILE.vpr [FILE.vpr ...]

Classes (the line count never changes, so the input's map is the mutant's map; each mutant is one edit of one line but
for the read-chain classes):
  drop-tk       `(!tk_X)` removed from one conjunction
  flip-tk       `!tk_X` turned into `tk_X`
  frame-drop-tk, frame-flip-tk, value-drop-tk, value-flip-tk, flag-drop-tk, flag-flip-tk
                (advisor report 1, finding 10; never sampled, each is run) the same edit in a user row's read chain, on ONE
                role alone: the framing disjunct, the value arm (`... ? X.v_T : ...`) or the flag arm (`... ? X.d_T : ...`)
                of the cell place of `tk_X`.  One mutant per method, token ghost and role, editing EVERY occurrence of that
                role at once (a lowering that built that one role with another guard); the single occurrences are among
                drop-tk and flip-tk, whose `kind` column then names the role
  value-arm-removed, flag-arm-removed
                (Audit LA, B1) ONE occurrence of a cell-place arm `(C) ? q.v_T : ` (`.d_T`) deleted from its chain, the other copies of the clause untouched
  value-arm-swapped, flag-arm-swapped
                ONE occurrence of a cell-place arm takes the condition of a neighbouring arm of the same chain (the other cell-place arm if the chain has one, else the next arm)
  other-tk      `!tk_X` turned into `!tk_Y`, Y the token ghost of another variable of the method
  out-of-guard  a line of a cell place without the place's guard (the antecedent of its permission invariant)
  no-null-test  `(O != null) ==> (block_of(A) != block_of(B))` turned into `block_of(A) != block_of(B)`
  wrong-root    O turned into a third root of the method
  own-root      O turned into the place's own root (the other one of the pair)

A verdict is relative to the input itself: a mutant is `refused` when the lint says of it something it does not say of the
unmutated input (the new messages are printed), else `clean`.  `--map-from NEW=BASE` carries BASE's position map onto a
hand-edited NEW (a line diff; added lines get no entry) and also prints what the lint says of NEW that it does not say of
BASE.  Exit status: 0 the battery ran (whatever the verdicts), 2 a usage or tool error.
"""
import argparse
import collections
import difflib
import importlib
import os
import re
import sys
from pathlib import Path

W = Path(__file__).resolve().parents[4]
IDENT = r"[A-Za-z_$][\w$']*"
TK_ASSIGN_RE = re.compile(rf"^\s*(?P<tk>tk_[\w$']+) := perm\(loc\(block_of\((?P<b>{IDENT})\), \(-1\)\)\.tok\) > none\s*$")
NOT_TK_RE = re.compile(r"!(?P<tk>tk_[\w$']+)")
NULLTEST_RE = re.compile(rf"\((?P<o>{IDENT}) != null\) ==> \(block_of\((?P<a>{IDENT})\) != block_of\((?P<b>{IDENT})\)\)")
BLOCK_ARG_RE = re.compile(rf"block_of\(({IDENT})\)")


def methods(lines: list[str]) -> list[tuple[int, int]]:
    """(first, last) line indices of each method: from `method` at column 0 to the next `}` at column 0."""
    out, i = [], 0
    while i < len(lines):
        if lines[i].startswith("method "):
            j = i
            # a method without a body ends before the next declaration (else its parameters would count among the next method's roots)
            while j < len(lines) - 1 and lines[j] != "}" and not lines[j + 1].startswith(("method ", "predicate ", "function ", "domain ", "field ")):
                j += 1
            out.append((i, j))
            i = j
        i += 1
    return out


def enclosing_group(text: str, start: int, end: int) -> tuple[int, int] | None:
    """The indices of the parentheses of the innermost group that holds text[start:end]."""
    depth, p = 0, None
    for i in range(start - 1, -1, -1):
        if text[i] == ")":
            depth += 1
        elif text[i] == "(":
            if depth == 0:
                p = i
                break
            depth -= 1
    if p is None:
        return None
    depth = 0
    for j in range(end, len(text)):
        if text[j] == "(":
            depth += 1
        elif text[j] == ")":
            if depth == 0:
                return p, j
            depth -= 1
    return None


def split_and(text: str) -> list[str]:
    parts, depth, last, i = [], 0, 0, 0
    while i < len(text):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
        elif depth == 0 and text.startswith(" && ", i):
            parts.append(text[last:i])
            last = i = i + 4
            continue
        i += 1
    parts.append(text[last:])
    return parts


def drop_conjunct(line: str, start: int, end: int) -> str | None:
    """`line` without the conjunct line[start:end] of the conjunction around it, or None when it is no conjunct."""
    atom = line[start:end]
    group = enclosing_group(line, start, end)
    if group is not None:
        p, q = group
        parts = split_and(line[p + 1:q])
        if len(parts) >= 2 and atom in parts:
            parts.remove(atom)
            new = parts[0] if len(parts) == 1 else "(" + " && ".join(parts) + ")"
            return line[:p] + new + line[q + 1:]
    if line[end:].startswith(" && "):
        return line[:start] + line[end + 4:]
    if line[:start].endswith(" && "):
        return line[:start - 4] + line[end:]
    return None


def without_guard(line: str, guard: str) -> str | None:
    """`line` with its one occurrence of `guard` gone: `G ==> E` is `E`, `(G && C) ==> E` is `C ==> E`, `if (G)` is `if (true)`."""
    i = line.find(guard)
    if i < 0:
        return None
    j = i + len(guard)
    if line.strip() == f"if ({guard}) {{":
        return line.replace(guard, "true", 1)
    if line[j:].startswith(" ==> "):
        return line[:i] + line[j + 5:]
    new = drop_conjunct(line, i, j)
    return new


ROLES = {"framing": "frame", "value-arm": "value", "flag-arm": "flag"}


def chain_role(line: str, start: int, end: int, tk: str) -> str | None:
    """The role in a read chain of the guard atom line[start:end] of the token ghost `tk`: it stands in the condition
    `... && ((q == B) && (kv > none))` (or `kd`) of the cell place's own amount.  `value-arm` or `flag-arm` when that
    condition selects a ternary arm, `framing` when it is a disjunct of the framing condition; None elsewhere (the
    place's invariants and rows)."""
    tag = tk.removeprefix("tk_")
    while (group := enclosing_group(line, start, end)) is not None:
        p, q = group
        parts = split_and(line[p + 1:q])
        for amount, arm in ((f"(kv_{tag} > none)", "value-arm"), (f"(kd_{tag} > none)", "flag-arm")):
            pairs = [split_and(c[1:-1]) for c in parts if c.startswith("(") and c.endswith(")")]
            # the pair `((q == B) && (kv_X > none))` the lowering writes: the amount beside no equality is a row of the place
            if any(len(s) == 2 and s[1] == amount and " == " in s[0] for s in pairs):
                return arm if line.startswith(" ? ", q + 1) else "framing"
        start, end = p, q + 1
    return None


def atom_span(line: str, m: re.Match) -> tuple[int, int]:
    """The span of `!tk_X` with its own parentheses, when it has them."""
    start, end = m.start(), m.end()
    if start > 0 and line[start - 1] == "(" and end < len(line) and line[end] == ")":
        return start - 1, end + 1
    return start, end


def line_kind(line: str) -> str:
    s = line.strip()
    for head, kind in (("invariant ", "invariant"), ("assert ", "assert"), ("if (!(", "ending-row"), ("if (", "if"), ("exhale ", "exhale"),
                       ("requires ", "requires"), ("ensures ", "ensures")):
        if s.startswith(head):
            return kind
    return "statement"


ARM_THEN_RE = re.compile(rf" \? (?P<read>[^?:]+?)\.(?P<f>[vd])_[\w$']+ : ")


def arms_of(line: str) -> list[tuple[int, int, str]]:
    """(start of the condition group, end of it, `v` or `d`) of every arm `(C) ? q.f_T : ` of the line, C over a place's amount."""
    out = []
    for m in ARM_THEN_RE.finditer(line):
        end = m.start()
        if not line[:end].endswith(")"):
            continue
        depth, p = 0, -1
        for i in range(end - 1, -1, -1):
            if line[i] == ")":
                depth += 1
            elif line[i] == "(":
                depth -= 1
                if depth == 0:
                    p = i
                    break
        if p >= 0 and " > none)" in line[p:end]:
            out.append((p, end, m.group("f")))
    return out


def arm_mutants(lines: list[str]) -> tuple[list[tuple[str, int, str, dict[int, str]]], list[str]]:
    out, notes = [], collections.Counter()
    for i, line in enumerate(lines):
        arms = arms_of(line)
        cell = [a for a in arms if "!tk_" in line[a[0]:a[1]]]
        for p, end, f in cell:
            kind = "value" if f == "v" else "flag"
            m = ARM_THEN_RE.match(line, end)
            out.append((f"{kind}-arm-removed", i, line_kind(line), {i: line[:p] + line[end + len(m.group(0)):]}))
            # the chain's next arm stands right after this one (`: (` then its condition); the one before it ends right before this one's group
            later = [a for a in arms if a[0] == m.end() + 1]
            earlier = [a for a in arms if (am := ARM_THEN_RE.match(line, a[1])) is not None and am.end() + 1 == p]
            near = sorted(later + earlier, key=lambda a: "!tk_" not in line[a[0]:a[1]])
            if not near:
                notes[f"{kind}-arm-swapped: a chain with no neighbouring arm (line {i + 1})"] += 1
                continue
            q, qe, _f = near[0]
            out.append((f"{kind}-arm-swapped", i, line_kind(line), {i: line[:p] + line[q:qe] + line[end:]}))
    return out, list(notes)


def mutants(lines: list[str]) -> tuple[list[tuple[str, int, str, dict[int, str]]], list[str]]:
    """([(class, first line index, the line's kind, {line index: new line})], notes on classes that have no mutant)."""
    out: list[tuple[str, int, str]] = []
    chains: list[tuple[str, int, str, dict[int, str]]] = []
    notes: collections.Counter[str] = collections.Counter()
    for first, last in methods(lines):
        tks = {m.group("tk"): m.group("b") for i in range(first, last + 1) if (m := TK_ASSIGN_RE.match(lines[i]))}
        roots = sorted({m.group(1) for i in range(first, last + 1) for m in BLOCK_ARG_RE.finditer(lines[i])},
                       key=lambda r: (not r.startswith(("v_", "hb_")), r))
        # the guard of each cell place, from its permission invariant `invariant G ==> (acc(B.v_T, ...`
        guards: dict[str, str] = {}
        for i in range(first, last + 1):
            gm = re.match(rf"^\s*invariant (?P<g>.+?) ==> \(?acc\({IDENT}\.[vd]_", lines[i])
            if gm is not None:
                for t in NOT_TK_RE.finditer(gm.group("g")):
                    guards[t.group("tk")] = gm.group("g")
        for tk in sorted({m.group("tk") for i in range(first, last + 1) for m in NOT_TK_RE.finditer(lines[i])} - set(guards)):
            notes[f"out-of-guard: `!{tk}` has no permission invariant `invariant G ==> acc(B.v_T, ...)` to read G from"] += 1
        # the read chains: every occurrence of one role of one token ghost together
        roles: dict[tuple[str, str], list[tuple[int, re.Match]]] = collections.defaultdict(list)
        for i in range(first, last + 1):
            for m in NOT_TK_RE.finditer(lines[i]):
                if (role := chain_role(lines[i], *atom_span(lines[i], m), m.group("tk"))) is not None:
                    roles[(m.group("tk"), role)].append((i, m))
        for (tk, role), at in sorted(roles.items()):
            for edit in ("drop", "flip"):
                new_lines: dict[int, str] = {}
                # from the right, so that an edit does not move the occurrences still to be made on its line
                for i, m in sorted(at, key=lambda x: (x[0], x[1].start()), reverse=True):
                    cur = new_lines.get(i, lines[i])
                    if edit == "flip":
                        new_lines[i] = cur[:m.start()] + tk + cur[m.end():]
                    elif (dropped := drop_conjunct(cur, *atom_span(lines[i], m))) is not None:
                        new_lines[i] = dropped
                    else:
                        notes[f"{ROLES[role]}-drop-tk: `!{tk}` is no conjunct at line {i + 1}"] += 1
                if new_lines:
                    chains.append((f"{ROLES[role]}-{edit}-tk", min(new_lines), role, new_lines))
        for tk in sorted(guards):
            if missing := [r for r in ROLES if (tk, r) not in roles]:
                notes[f"`{tk}`: no user row's read chain with a {', '.join(missing)} over its cell place"] += 1
        for i in range(first, last + 1):
            line = lines[i]
            for m in NOT_TK_RE.finditer(line):
                tk = m.group("tk")
                start, end = atom_span(line, m)
                new = drop_conjunct(line, start, end)
                if new is None:
                    notes[f"drop-tk: `!{tk}` is no conjunct at line {i + 1} (not mutated)"] += 1
                else:
                    out.append(("drop-tk", i, new))
                out.append(("flip-tk", i, line[:m.start()] + tk + line[m.end():]))
                others = sorted((t for t, b in tks.items() if b != tks.get(tk)), key=lambda t: (not t.startswith("tk_"), t))
                if others:
                    out.append(("other-tk", i, line[:m.start()] + "!" + others[0] + line[m.end():]))
                else:
                    notes["other-tk: a method with one token ghost (no other variable's to name)"] += 1
            for tk, guard in guards.items():
                if guard in line:
                    new = without_guard(line, guard)
                    if new is None:
                        notes[f"out-of-guard: the guard of `{tk}` is no antecedent at line {i + 1} (not mutated)"] += 1
                    else:
                        out.append(("out-of-guard", i, new))
            for m in NULLTEST_RE.finditer(line):
                o, a, b = m.group("o"), m.group("a"), m.group("b")
                rep = lambda s: line[:m.start("o")] + s + line[m.end("o"):]
                out.append(("no-null-test", i, line[:m.start()] + f"block_of({a}) != block_of({b})" + line[m.end():]))
                third = [r for r in roots if r not in (o, a, b)]
                if third:
                    out.append(("wrong-root", i, rep(third[0])))
                else:
                    notes["wrong-root: a method with no third root"] += 1
                own = a if o == b else b if o == a else None
                if own is None:
                    notes[f"own-root: the tested name `{o}` is neither root of the pair (line {i + 1})"] += 1
                else:
                    out.append(("own-root", i, rep(own)))
    if not any(c == "drop-tk" for c, _i, _l in out):
        notes["no `!tk_` in the file: no cell place of a pointer local of an array-allocated type here"] += 1
    singles = []
    for cls, i, new in out:
        role = None
        if cls in ("drop-tk", "flip-tk", "other-tk"):
            # which atom was edited: the first position at which the two lines differ
            old = lines[i]
            pos = next((k for k, (a, b) in enumerate(zip(old, new)) if a != b), min(len(old), len(new)))
            found = [m for m in NOT_TK_RE.finditer(old) if m.end() >= pos]
            if found:
                role = chain_role(old, *atom_span(old, found[0]), found[0].group("tk"))
        singles.append((cls, i, role or line_kind(lines[i]), {i: new}))
    return singles + chains, [f"{k} [x{v}]" if v > 1 else k for k, v in sorted(notes.items())]


def carried_map(base_vpr: Path, new_lines: list[str]) -> str | None:
    """BASE's position map on the hand-edited lines: an unchanged line and a line edited in place keep their entries; an added check line (which the hand
    edit has no entry for, and the lowering's own output would) takes the unbracketed entries of the nearest line above it
    with the same keyword.  The entries of an added line are stand-ins: they say nothing about the lowering's positions."""
    mapf = base_vpr.with_name(base_vpr.name + ".map")
    if not mapf.is_file():
        return None
    old = base_vpr.read_text(encoding="utf-8").split("\n")
    at: dict[int, int] = {}
    for tag, i1, i2, j1, _j2 in difflib.SequenceMatcher(None, old, new_lines, autojunk=False).get_opcodes():
        # a line edited in place (a replaced block of the same length) is the same row: it keeps its own entries
        if tag == "equal" or (tag == "replace" and i2 - i1 == _j2 - j1):
            at.update({i1 + k + 1: j1 + k + 1 for k in range(i2 - i1)})
    head: list[str] = []
    rows: dict[int, list[list[str]]] = {}
    for row in mapf.read_text(encoding="utf-8").split("\n"):
        cols = row.split("\t")
        if not cols[0].isdigit():
            if row:
                head.append(row)
        elif int(cols[0]) in at:
            n = at[int(cols[0])]
            rows.setdefault(n, []).append([str(n), *cols[1:]])
    kept = set(at.values())
    keyword = re.compile(r"^\s*(assert|invariant|requires|ensures)\b")
    for j, line in enumerate(new_lines, 1):
        km = keyword.match(line)
        if j in kept or km is None:
            continue
        for i in range(j - 1, 0, -1):
            om = keyword.match(new_lines[i - 1])
            plain = [c for c in rows.get(i, []) if "[" not in c[1]]
            if om is not None and om.group(1) == km.group(1) and plain:
                rows[j] = [[str(j), *c[1:]] for c in plain]
                break
    return "\n".join(head + ["\t".join(c) for n in sorted(rows) for c in rows[n]] + [""])


def messages(problems: list[str], path: Path) -> collections.Counter:
    """The problems of a file without their path and line: what two files can be compared by."""
    out: collections.Counter = collections.Counter()
    for p in problems:
        out[re.sub(r"^:\d+:\s*|^:\s*", "", p.replace(str(path), ""))] += 1
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="+", type=Path)
    ap.add_argument("--out", required=True, type=Path)
    ap.add_argument("--scripts", type=Path, default=W / "scripts", help="the scripts directory whose lint_viper.py judges")
    ap.add_argument("--map-from", action="append", default=[], metavar="NEW=BASE")
    ap.add_argument("--no-token-check", action="store_true", help="the text rules only (record 0067 item 17 off); say so in a report")
    ap.add_argument("--no-lint", action="store_true", help="write the mutants and the manifest only")
    ap.add_argument("--arms", action="store_true", help="only the four arm classes (value-arm-removed, ...)")
    args = ap.parse_args()
    pairs: dict[Path, Path] = {}
    for spec in args.map_from:
        new, _, base = spec.partition("=")
        pairs[Path(new).resolve()] = Path(base).resolve()
    args.out.mkdir(parents=True, exist_ok=True)

    units = []  # (name, input path, [files: (class, line, before, after, path)], base path or None)
    seen: collections.Counter = collections.Counter()
    for f in args.files:
        f = f.resolve()
        name = f.name.removesuffix(".vpr")
        seen[name] += 1
        if seen[name] > 1:
            name = f"{name}-{seen[name]}"
        d = args.out / name
        d.mkdir(exist_ok=True)
        lines = f.read_text(encoding="utf-8").split("\n")
        base = pairs.get(f)
        own_map = f.with_name(f.name + ".map")
        map_text = own_map.read_text(encoding="utf-8") if own_map.is_file() else (carried_map(base, lines) if base else None)
        if map_text is None:
            print(f"{name}: no position map (the lint will say so of every file of it)")

        def write(stem: str, content: list[str]) -> Path:
            p = d / f"{stem}.vpr"
            p.write_text("\n".join(content), encoding="utf-8")
            if map_text is not None:
                p.with_name(p.name + ".map").write_text(map_text, encoding="utf-8")
            return p

        made = [("input", "0", "", "", write("input", lines), "-")]
        if base:
            made.append(("base-of-input", "0", "", "", base, "-"))
        ms, notes = arm_mutants(lines)
        if not args.arms:
            more, other_notes = mutants(lines)
            ms, notes = more + ms, other_notes + notes
        for k, (cls, i, kind, edits) in enumerate(ms, 1):
            content = list(lines)
            for j, new in edits.items():
                content[j] = new
            at = ",".join(str(j + 1) for j in sorted(edits))
            made.append((cls, at, lines[i].strip(), edits[i].strip(), write(f"m{k:03d}-{cls}-L{i + 1}", content), kind))
        units.append((name, f, made, notes))

    with (args.out / "manifest.tsv").open("w", encoding="utf-8") as mf:
        mf.write("input\tclass\tline\tkind\tfile\tbefore\tafter\n")
        for name, f, made, _notes in units:
            for cls, ln, before, after, p, kind in made:
                mf.write(f"{name}\t{cls}\t{ln}\t{kind}\t{p}\t{before}\t{after}\n")
    total = sum(len(m) for _n, _f, m, _no in units)
    print(f"{total} files ({sum(1 for _n, _f, m, _no in units for x in m if x[1] != "0")} mutants) of {len(units)} inputs; manifest {args.out / 'manifest.tsv'}")
    for name, _f, _m, notes in units:
        for n in notes:
            print(f"  note {name}: {n}")
    if args.no_lint:
        return 0

    os.environ["CERASTES_JOBS"] = "1"
    sys.path.insert(0, str(args.scripts.resolve()))
    lint = importlib.import_module("lint_viper")
    if args.no_token_check:
        lint.TOKEN_CHECK = False
    paths = [x[4] for _n, _f, m, _no in units for x in m]
    tokens, tokens_error = lint.token_check_files(paths)
    if tokens_error is not None:
        print(f"lint_battery: the token check cannot run: {tokens_error}", file=sys.stderr)
        return 2
    print(f"lint: {Path(lint.__file__)}; token check {'on' if lint.TOKEN_CHECK else 'OFF'}")

    counts: dict[tuple[str, str], list[int]] = collections.defaultdict(lambda: [0, 0])
    rules: collections.Counter = collections.Counter()
    with (args.out / "results.tsv").open("w", encoding="utf-8") as rf:
        rf.write("input\tclass\tline\tkind\tverdict\tfile\tnew messages\n")
        for name, _f, made, _notes in units:
            got = {x[4]: messages(lint.lint_file(x[4], tokens, None), x[4]) for x in made}
            inp = got[made[0][4]]
            print(f"\n== {name}: the unmutated input has {sum(inp.values())} problem(s)")
            for msg, n in inp.items():
                print(f"   {'x' + str(n) + ' ' if n > 1 else ''}{msg[:400]}")
            for cls, ln, _before, _after, p, kind in made[1:]:
                if cls == "base-of-input":
                    print(f"   its base has {sum(got[p].values())} problem(s); in the input and not in the base: {sum((inp - got[p]).values())}")
                    continue
                new = got[p] - inp
                gone = inp - got[p]
                verdict = "refused" if new else "clean"
                counts[(cls, kind)][0 if new else 1] += 1
                for msg in new:
                    rules[(cls, re.sub(r"`[^`]*`", "`.`", msg)[:220])] += 1
                extra = " || ".join(new) + ("" if not gone else " || GONE: " + " || ".join(gone))
                rf.write(f"{name}\t{cls}\t{ln}\t{kind}\t{verdict}\t{p}\t{extra}\n")

    print("\nclass\tline kind\trefused\tclean")
    for (cls, kind), (r, c) in sorted(counts.items()):
        print(f"{cls}\t{kind}\t{r}\t{c}")
    print("\nrefusing messages (names folded to `.`):")
    for (cls, msg), n in sorted(rules.items()):
        print(f"  [{cls}] x{n} {msg}")
    print(f"\nrows: {args.out / 'results.tsv'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
