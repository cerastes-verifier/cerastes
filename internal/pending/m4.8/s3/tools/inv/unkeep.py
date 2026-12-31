#!/usr/bin/env python3
"""unkeep.py NEW_TREE BASE_TREE [--list FILE] [--out DIR] | unkeep.py IN.vpr OUT.vpr BASE.vpr | unkeep.py --test

The inverse of record 0085's rules A to C (row S20, "Loop values"), for the proof that a program's Viper changed only as
the rules say.  It works only on the invariants of loops, line by line, and undoes exactly two shapes:

  (a) an ADDED value conjunct of an array or range place, whose one trigger set is the VALUE READ,
        invariant [G ==> ](forall k: Int[, j: Int[, l: Int]] :: { T.v_S } (IN) ==> (T.v_S == old[lh_N](T.v_S)))
      with N the label of this loop and no amount in G or IN (a heap part's kept values stand under an amount guard and
      are not part of the rules): the line goes.  Its form says that it was added (a line the base emits carries the slot
      `T` as its trigger set), so the base is not asked: one that the base held would show as a difference;
  (c) rule D's ghost of the index: `var li_X: Int`, its one assignment `li_X := E`, the invariant `li_X <= E` (also alone
      in a nested loop) and the value conjunct under `k < li_X` (shape (a), with the slot or the value read as its trigger); `li_` is no other
      name's prefix, so every line that names a ghost must be one of these, and a ghost must be declared once, assigned
      once, bounded and used;
  (b) a WIDER guard on the kept-value conjunct of a scalar place, `(kv_X > none) ==> (E == vs_X)`, alone or as the last
      operand of the antecedent: it goes back to `((none < kv_X) && (kv_X < write))`.

Whether a scalar guard was widened is decided by the base: a line that the base's same loop (same method, same loop in
it) holds too is left alone, and a wide guard is narrowed only where the base holds the narrow line.  Shape (a) needs no
base.  A kept-value line that the base does not hold and that is neither shape is refused.  Every other line is
left alone, so that the tool can stand before or after another row's inverse; the comparison with the base then finds it.
A self-test file's header names lines of the file itself (`// expect: error .. @ L<n>`): each moves with its line, and one
that names a removed line is refused.  The `.map` beside a `.vpr` loses the rows of removed lines and keeps the others on their new line numbers."""

from __future__ import annotations

import re
import sys
from collections import Counter
from pathlib import Path

CHECKOUT = re.compile(r"/[^\s\"]*?/\.claude/worktrees/[^/\s]+(?:/build/m4.8/s[0-9]+/[A-Za-z0-9_-]+-wt)?/")
ID = r"[A-Za-z_][A-Za-z0-9_]*"
METHOD = re.compile(rf"^method ({ID})\(")
LABEL = re.compile(r"^label (lh_\d+)$")
# an amount of any kind: a heap part's kept values stand under one and no rule of the row touches them
AMOUNT = re.compile(r"(?<![A-Za-z0-9_])(?:kav|kv|kd|aw_[a-z]*|kt|kl)_?[A-Za-z0-9_]*(?![A-Za-z0-9_(])|(?<![A-Za-z0-9_])(?:perm|write|none)(?![A-Za-z0-9_])")


class Refused(Exception):
    pass


def group(s: str, i: int) -> int:
    """s[i] is `(`: the index after its `)`."""
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0:
                return j + 1
    raise Refused(f"unbalanced parentheses: {s[:80]!r}")


def unparen(s: str) -> str:
    return s[1:-1] if s.startswith("(") and group(s, 0) == len(s) else s


def top_split(s: str, op: str) -> list[str]:
    """The operands of `op` at depth 0."""
    out, depth, start, i = [], 0, 0, 0
    while i < len(s):
        if s[i] in "([{":
            depth += 1
        elif s[i] in ")]}":
            depth -= 1
        elif depth == 0 and s.startswith(op, i):
            out.append(s[start:i])
            i += len(op)
            start = i
            continue
        i += 1
    out.append(s[start:])
    return out


def implication(s: str) -> tuple[str | None, str]:
    """`G ==> C` gives (G, C); anything else (None, s)."""
    parts = top_split(s, " ==> ")
    return (parts[0], parts[1]) if len(parts) == 2 else (None, s)


def kept_old(expr: str, label: str) -> bool:
    """expr is `V.v_S == old[label](V.v_S)` with one and the same V on both sides."""
    eq = top_split(expr, " == ")
    if len(eq) != 2:
        return False
    value = eq[0]
    return bool(re.search(rf"\.v_{ID}$", value)) and eq[1] == f"old[{label}]({value})"


def has_value_old(body: str) -> bool:
    """A conjunct that says a value field keeps what it held at a loop's label."""
    return bool(re.search(rf"\.v_{ID}\)? == old\[lh_\d+\]\(", body))


BINDERS = re.compile(r"^forall (k: Int(?:, j: Int(?:, l: Int)?)?) :: ((?:\{ [^{}]+ \} )+)(.*)$")
TRIGGER = re.compile(r"\{ ([^{}]+) \}")


def added_value(body: str, label: str | None) -> bool:
    """Shape (a), in the loop of `label`: one trigger set, the value read, and the value kept is that one."""
    if label is None or not value_conjunct(body, label):
        return False
    triggers, concl = quantified(body)
    value = top_split(unparen(concl), " == ")[0]
    return len(triggers) == 1 and triggers[0] == value and bool(re.search(rf"\.v_{ID}$", value))


def quantified(body: str) -> tuple[list[str], str]:
    """A conjunct that `value_conjunct` accepts: its trigger sets and its conclusion."""
    guard, rest = implication(body)
    quant = unparen(rest) if guard is not None and rest.startswith("(forall ") else body
    m = BINDERS.match(quant)
    assert m is not None
    return TRIGGER.findall(m.group(2)), implication(m.group(3))[1]


def value_conjunct(body: str, label: str | None = None) -> bool:
    """`[G ==> ]forall .. (IN) ==> (V == old[label](V))` with no amount in G or IN; with no label, of any loop."""
    guard, rest = implication(body)
    if guard is not None and rest.startswith("(forall "):
        rest = unparen(rest)
    else:
        rest = body
        guard = None
    m = BINDERS.match(rest)
    if not m:
        return False
    cond, concl = implication(m.group(3))
    if cond is None:
        return False
    if AMOUNT.search(cond) or (guard is not None and AMOUNT.search(guard)):
        return False
    if label is None:
        found = re.search(r" == old\[(lh_\d+)\]\(", concl)
        if not found:
            return False
        label = found.group(1)
    return kept_old(unparen(concl), label)


def narrow(body: str) -> str | None:
    """Shape (b): the line before the rules, or None where `body` is not a wide kept-value conjunct."""
    ante, concl = implication(body)
    if ante is None:
        return None
    m = re.match(rf"^\((.*) == vs_({ID})\)$", concl)
    if not m:
        return None
    name = m.group(2)
    wide = f"(kv_{name} > none)"
    tight = f"((none < kv_{name}) && (kv_{name} < write))"
    if ante == wide:
        return f"{tight} ==> {concl}"
    inner = unparen(ante)
    ops = top_split(inner, " && ")
    if len(ops) == 2 and ops[1] == wide:
        return f"({ops[0]} && {tight}) ==> {concl}"
    return None


def is_vs_line(body: str) -> bool:
    ante, concl = implication(body)
    return bool(re.match(rf"^\(.* == vs_{ID}\)$", concl)) and ante is not None


def loops(lines: list[str]) -> dict[tuple[str, int], tuple[str | None, list[int]]]:
    """(method, ordinal of the loop in it) -> (the label before the `while`, the indexes of its invariant lines)."""
    out: dict[tuple[str, int], tuple[str | None, list[int]]] = {}
    method, n, label, current = "", 0, None, None
    for i, line in enumerate(lines):
        s = line.strip()
        m = METHOD.match(line)
        if m:
            method, n, label, current = m.group(1), 0, None, None
            continue
        lm = LABEL.match(s)
        if lm:
            label = lm.group(1)
            continue
        if s.startswith("while "):
            current = (method, n)
            out[current] = (label, [])
            n += 1
            label = None
            continue
        if current is not None:
            if s.startswith("invariant "):
                out[current][1].append(i)
                continue
            if s == "{":
                current = None
                continue
    return out


GHOST = re.compile(r"(?<![A-Za-z0-9_])li_[A-Za-z0-9_]+")


def ghosts(new: list[str], base: list[str]) -> tuple[set[int], Counter]:
    """Shape (c): the indexes of rule D's ghost lines, and the count of them."""
    had = Counter(x.strip() for x in base if GHOST.search(x))
    drop: set[int] = set()
    done: Counter = Counter()
    method = ""
    seen: dict[tuple[str, str], Counter] = {}
    label = None
    for i, line in enumerate(new):
        m = METHOD.match(line)
        if m:
            method, label = m.group(1), None
        s = line.strip()
        lm = LABEL.match(s)
        if lm:
            label = lm.group(1)
        names = set(GHOST.findall(s))
        if not names:
            continue
        if had[s] > 0:
            had[s] -= 1
            continue
        if len(names) != 1:
            raise Refused(f"`{method}`: two ghosts in one line: {s[:160]!r}")
        g = names.pop()
        c = seen.setdefault((method, g), Counter())
        if s == f"var {g}: Int":
            c["declared"] += 1
        elif re.match(rf"^{g} := {ID}(\(\))?$", s):
            c["assigned"] += 1
        elif re.match(rf"^invariant {g} <= {ID}(\(\))?$", s):
            c["bounded"] += 1
        else:
            body = s[len("invariant "):] if s.startswith("invariant ") else ""
            _, rest = implication(body)
            quant = unparen(rest) if rest.startswith("(forall ") else body
            q = BINDERS.match(quant)
            cond = implication(q.group(3))[0] if q else None
            operands = top_split(unparen(cond), " && ") if cond else []
            # the last operand bounds the slot: `k < li` for an array place, `k < offset_of(base) + li` for a range place
            if (not operands or not re.match(rf"^\(k < (?:{g}|\(offset_of\({ID}\) \+ {g}\))\)$", operands[-1])
                    or not value_conjunct(body)):
                raise Refused(f"`{method}`: a line with a ghost of no known shape: {s[:160]!r}")
            c["used"] += 1
        drop.add(i)
        done["ghost"] += 1
    for (method, g), c in seen.items():
        if c["declared"] != 1 or c["assigned"] != 1 or c["bounded"] < 1 or c["used"] < 1:
            raise Refused(f"`{method}`: the ghost `{g}` is declared {c['declared']}, assigned {c['assigned']}, "
                          f"bounded {c['bounded']}, used {c['used']} times")
    return drop, done


EXPECT_AT = re.compile(r"^(// expect: .* @ L)(\d+)$")


def move_expects(out: list[str], origin: list[int]) -> None:
    """The header lines of a self-test file name lines of the file: each follows its line."""
    new_of = {o: i for i, o in enumerate(origin, 1)}
    for i, line in enumerate(out):
        m = EXPECT_AT.match(line)
        if m:
            if int(m.group(2)) not in new_of:
                raise Refused(f"an expected error names a removed line: {line!r}")
            out[i] = f"{m.group(1)}{new_of[int(m.group(2))]}"


def inverse(new: list[str], base: list[str]) -> tuple[list[str], list[int], Counter]:
    """The text before the rules; for each of its lines the input line (1-based) it comes from; what was undone."""
    drop, done = ghosts(new, base)
    change: dict[int, str] = {}
    base_loops = loops(base)
    for key, (label, rows) in loops(new).items():
        had: Counter = Counter(base[i].strip() for i in base_loops.get(key, (None, []))[1])
        # the lines that stand in both are kept, each as often as the base has it
        fresh: list[int] = []
        for i in rows:
            if i in drop:
                continue
            s = new[i].strip()
            if added_value(s[len("invariant "):], label):
                drop.add(i)
                done["added"] += 1
            elif had[s] > 0:
                had[s] -= 1
            else:
                fresh.append(i)
        for i in fresh:
            line = new[i]
            body = line.strip()[len("invariant "):]
            tight = narrow(body)
            if tight is not None:
                twin = f"invariant {tight}"
                if had[twin] <= 0:
                    raise Refused(f"`{key[0]}`: a wide kept-value guard whose narrow line the base does not hold: "
                                  f"{body[:160]!r}")
                had[twin] -= 1
                change[i] = line.replace(f"invariant {body}", twin)
                done["widened"] += 1
                continue
            if has_value_old(body) and not AMOUNT.search(body):
                raise Refused(f"`{key[0]}`: a kept-value conjunct of no known shape: {body[:160]!r}")
            if is_vs_line(body) and "kv_" not in body:
                raise Refused(f"`{key[0]}`: a kept-value conjunct of no known shape: {body[:160]!r}")
    out, origin = [], []
    for i, line in enumerate(new):
        if i not in drop:
            out.append(change.get(i, line))
            origin.append(i + 1)
    move_expects(out, origin)
    return out, origin, done


def restore_map(rows: list[str], origin: list[int], total: int) -> list[str]:
    """The map's rows of removed lines go; the others name the output's lines."""
    new_of = {o: i for i, o in enumerate(origin, 1)}
    out = []
    for row in rows:
        if row == "":
            out.append(row)
            continue
        first, tab, rest = row.partition("\t")
        if not tab or not first.isdigit() or not 1 <= int(first) <= total:
            raise Refused(f"a map row that does not start with a line of the file: {row[:120]!r}")
        if int(first) in new_of:
            out.append(f"{new_of[int(first)]}\t{rest}")
    return out


def apply(vpr: str, mp: str | None, base: str) -> tuple[str, str | None, Counter]:
    lines = vpr.split("\n")
    out, origin, done = inverse(lines, base.split("\n"))
    om = None if mp is None else "\n".join(restore_map(mp.split("\n"), origin, len(lines)))
    return "\n".join(out), om, done


def norm(text: str) -> str:
    return CHECKOUT.sub("W/", text)


def read(path: Path) -> str | None:
    return norm(path.read_text()) if path.exists() else None


def compare(new: tuple[str, str | None], base: tuple[str, str | None], done: Counter | None = None,
            out_path: Path | None = None) -> str:
    """`identical`, `restored`, or the reason why the pair is refused."""
    if new == base:
        if out_path is not None:
            write(out_path, new)
        return "identical"
    try:
        out, om, d = apply(new[0], new[1], base[0])
    except Refused as e:
        return f"refused: {e}"
    if out_path is not None:
        write(out_path, (out, om))
    if done is not None:
        done.update(d)
    if out != base[0]:
        x, y = out.split("\n"), base[0].split("\n")
        first = next((i + 1 for i, (p, q) in enumerate(zip(x, y)) if p != q), min(len(x), len(y)) + 1)
        return f"refused: the inverse's text differs from the base's from line {first}"
    if om != base[1]:
        return "refused: the inverse's map differs from the base's"
    return "restored"


def write(path: Path, pair: tuple[str, str | None]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(pair[0])
    if pair[1] is not None:
        Path(str(path) + ".map").write_text(pair[1])


def compare_trees(new: Path, base: Path, listing: Path | None, out: Path | None) -> int:
    def walk(root: Path) -> set[str]:
        return {p.relative_to(root).as_posix() for p in root.rglob("*.vpr")}

    a, b = walk(new), walk(base)
    counts: dict[str, list[str]] = {"identical": [], "restored": [], "failed": []}
    done: Counter = Counter()
    for rel in sorted(a & b):
        got = compare((read(new / rel), read(new / (rel + ".map"))), (read(base / rel), read(base / (rel + ".map"))),
                      done, None if out is None else out / rel)
        if got in counts:
            counts[got].append(rel)
        else:
            counts["failed"].append(f"{rel}: {got}")
    print(f"{len(a & b)} programs in both trees: identical {len(counts['identical'])}, restored by the inverse "
          f"{len(counts['restored'])}, failed {len(counts['failed'])}; only in new {len(a - b)}, only in base {len(b - a)}")
    print(f"undone in the compared programs: added conjuncts {done['added']}, widened guards {done['widened']}, "
          f"ghost lines {done['ghost']}")
    for x in counts["failed"][:40]:
        print(f"  FAIL {x}")
    if listing is not None:
        listing.write_text("".join(f"{r}\n" for r in counts["restored"]))
    return 1 if counts["failed"] else 0


# --- the self-test -------------------------------------------------------------------------------------------------

_V = "loc(member(loc(block_of(v_v__0), k), 0), 0)"
_T = f"{{ {_V} }}"
_IN = "((0 <= k) && (k < 3))"
# the one trigger set of an added row: the value read
_TT = f"{{ {_V}.v_int }}"
_KEEP = f"forall k: Int :: {_TT} {_IN} ==> ({_V}.v_int == old[lh_0]({_V}.v_int))"
_GKEEP = f"(v_p__1 != null) ==> (forall k: Int :: {_TT} {_IN} ==> ({_V}.v_int == old[lh_0]({_V}.v_int)))"
_K2 = f"forall k: Int, j: Int :: {_TT} (({_IN[1:-1]}) && ((0 <= j) && (j < 2))) ==> ({_V}.v_int == old[lh_0]({_V}.v_int))"
_K3 = (f"forall k: Int, j: Int, l: Int :: {_TT} (({_IN[1:-1]}) && ((0 <= l) && (l < 2))) ==> "
       f"({_V}.v_int == old[lh_0]({_V}.v_int))")
# the form of a row the base emits: the slot as the one trigger set
_BKEEP = f"forall k: Int :: {_T} {_IN} ==> ({_V}.v_int == old[lh_0]({_V}.v_int))"
_HEAP = (f"((v_r__2 != null) && tk_h2__0) ==> (forall k: Int :: {_T} ({_IN} && ((kav_h2_0__0 > none) && "
         f"(kav_h2_0__0 < write))) ==> ({_V}.v_int == old[lh_0]({_V}.v_int)))")
_ACC = f"forall k: Int :: {_T} {_IN} ==> acc({_V}.v_int)"
_SAME = "(v_s.v_int == vs_s__0)"
_GSAME = "(p_q.v_int == vs_q__0)"
_NARROW = f"((none < kv_s__0) && (kv_s__0 < write)) ==> {_SAME}"
_GNARROW = f"((p_q != null) && ((none < kv_q__0) && (kv_q__0 < write))) ==> {_GSAME}"
_WIDE = f"(kv_s__0 > none) ==> {_SAME}"
_GWIDE = f"((p_q != null) && (kv_q__0 > none)) ==> {_GSAME}"
_KEPT = f"(kv_t__0 > none) ==> (v_t.v_int == vs_t__0)"


def _sample(rows: list[str], extra_after: str = "") -> str:
    lines = ["method f__0() returns (res: Int)", "{", "  label lh_0", "  while (b)"]
    lines += [f"    invariant {r}" for r in rows]
    lines += ["  {", "    assert b", "  }", f"  assert perm(v_s.v_int) == write{extra_after}", "}", ""]
    return "\n".join(lines)


def _pair(rows: list[str]) -> tuple[str, str]:
    """A file and a map in which every row's text names the line's consequent (a narrowed guard keeps it)."""
    v = _sample(rows)
    m = "".join(f"{i}\tfail\tc\tt.c\t1\t1\t{line.strip().split(' ==> ')[-1][:200]}\n" for i, line in enumerate(v.split("\n"), 1)
                if line.strip().startswith(("invariant ", "assert ")))
    return v, m


def self_test() -> int:
    problems: list[str] = []

    def expect(name: str, got: str, want: str) -> None:
        if not got.startswith(want):
            problems.append(f"{name}: wanted {want!r}, got {got!r}")
        else:
            print(f"ok  {name}")

    old_rows = [_ACC, _NARROW, _GNARROW, _KEPT, _HEAP]
    old = _pair(old_rows)
    expect("identical", compare(old, old), "identical")
    # shape (a): every form of the added conjunct
    for name, row in (("plain", _KEEP), ("guarded", _GKEEP), ("two variables", _K2), ("three variables", _K3)):
        expect(f"added, {name}", compare(_pair(old_rows[:1] + [row] + old_rows[1:]), old), "restored")
    # shape (b): alone and as the last operand
    expect("widened", compare(_pair([_ACC, _WIDE, _GNARROW, _KEPT, _HEAP]), old), "restored")
    expect("widened, guarded", compare(_pair([_ACC, _NARROW, _GWIDE, _KEPT, _HEAP]), old), "restored")
    expect("all at once", compare(_pair([_ACC, _KEEP, _WIDE, _GWIDE, _GKEEP, _KEPT, _HEAP]), old), "restored")
    # the base's own kept conjunct (one trigger set) is not removed, and an added one beside it is
    withkeep = _pair(old_rows + [_BKEEP])
    expect("the base's own kept conjunct stays", compare(_pair(old_rows + [_BKEEP, _KEEP, _GKEEP]), withkeep), "restored")
    expect("refused: a second copy of the base's line", compare(_pair(old_rows + [_BKEEP, _BKEEP]), withkeep),
           "refused: `f__0`: a kept-value conjunct")
    expect("refused: the base's line with the value read as its trigger", compare(_pair(old_rows + [_KEEP]), withkeep),
           "refused: the inverse's text differs")
    # another row's change on another line is left alone, and the comparison reports it
    other = _pair([_ACC.replace("acc(", "acc(wildcard, "), _WIDE, _GNARROW, _KEPT, _HEAP])
    expect("another line changed", compare(other, old), "refused: the inverse's text differs")
    changed = (old[0].replace("== write", "> none"), old[1])
    expect("a line outside the loop changed", compare(changed, old), "refused")
    moved = _pair(old_rows[::-1])
    expect("rows in another order", compare(moved, old), "refused")
    expect("a row removed", compare(_pair(old_rows[1:]), old), "refused")
    # refusals: shapes the rules do not make
    for name, row in (
            ("two receivers", _KEEP.replace(f"old[lh_0]({_V}.v_int)", "old[lh_0](loc(block_of(v_w__0), k).v_int)")),
            ("another loop's label", _KEEP.replace("lh_0", "lh_1")),
            ("no quantifier", "v_s.v_int == old[lh_0](v_s.v_int)"),
            ("a quantifier without a condition", f"forall k: Int :: {_TT} {_V}.v_int == old[lh_0]({_V}.v_int)"),
            ("the slot as trigger (the base's form)", _BKEEP),
            ("two trigger sets", _KEEP.replace(_TT, f"{_T} {_TT}")),
            ("a trigger that is the flag", _KEEP.replace(_TT, f"{{ {_V}.d_int }}")),
            ("a trigger that is another value", _KEEP.replace(_TT, "{ v_w__0.v_int }"))):
        expect(f"refused: {name}", compare(_pair(old_rows + [row]), old), "refused: `f__0`: a kept-value conjunct")
    expect("refused: an added heap part is left and found", compare(_pair(old_rows + [_HEAP]), old),
           "refused: the inverse's text differs")
    expect("refused: a wide guard with no narrow base line",
           compare(_pair(old_rows + ["(kv_u__0 > none) ==> (v_u.v_int == vs_u__0)"]), old), "refused: `f__0`: a wide")
    expect("refused: a narrow line that the base holds once and two wide ones",
           compare(_pair([_ACC, _WIDE, _WIDE, _GNARROW, _KEPT, _HEAP]), old), "refused: `f__0`: a wide")
    expect("refused: a kept-value line with no held guard",
           compare(_pair(old_rows + ["b ==> (v_u.v_int == vs_u__0)"]), old), "refused: `f__0`: a kept-value")
    expect("a map row changed", compare((old[0], old[1].replace("t.c", "u.c")), old), "refused")
    # shape (c): rule D's ghost, its assignment, bound and conjunct; in a nested loop the bound alone
    g = "li_v_i__1__0"
    keep_d = f"forall k: Int :: {_T} (({_IN[1:-1]}) && (k < {g})) ==> ({_V}.v_int == old[lh_0]({_V}.v_int))"
    keep_dd = keep_d.replace(_T, _TT)
    base_d = _sample([_ACC, _NARROW])
    def with_d(rows: list[str], head: list[str]) -> str:
        v = _sample(rows).split("\n")
        return "\n".join(v[:2] + head + v[2:])

    head = [f"  var {g}: Int", f"  {g} := v_i__1"]
    bound = f"{g} <= v_i__1"
    expect("ghost", compare((with_d([_ACC, _NARROW, bound, keep_d], head), None), (base_d, None)), "restored")
    expect("ghost, the value read as trigger", compare((with_d([_ACC, _NARROW, bound, keep_dd], head), None), (base_d, None)),
           "restored")
    expect("ghost, nested bound", compare((with_d([_ACC, bound, _NARROW, bound, keep_d], head), None), (base_d, None)),
           "restored")
    for name, rows, hd in (
            ("no bound", [_ACC, _NARROW, keep_d], head),
            ("no conjunct", [_ACC, _NARROW, bound], head),
            ("not assigned", [_ACC, _NARROW, bound, keep_d], head[:1]),
            ("assigned twice", [_ACC, _NARROW, bound, keep_d], head + head[1:]),
            ("another use", [_ACC, _NARROW, bound, keep_d, f"{g} > 0"], head),
            ("strict bound", [_ACC, _NARROW, f"{g} < v_i__1", keep_d], head),
            ("conjunct not below the ghost", [_ACC, _NARROW, bound, keep_d.replace(f"(k < {g})", f"(k <= {g})")], head)):
        expect(f"refused: ghost, {name}", compare((with_d(rows, hd), None), (base_d, None)), "refused: `f__0`:")
    # the map moves with the lines: the added conjunct's rows go, the later rows move up
    # a self-test file's expected lines move with their lines
    def with_expect(rows: list[str], at: int) -> tuple[str, None]:
        return f"// expect: error assert:assertion.false @ L{at}\n{_sample(rows)}", None
    rows = old_rows[:1] + [_KEEP] + old_rows[1:]
    at = with_expect(old_rows, 0)[0].split("\n").index("    assert b") + 1
    expect("an expected line moves", compare(with_expect(rows, at + 1), with_expect(old_rows, at)), "restored")
    expect("refused: an expected line that stayed", compare(with_expect(rows, at), with_expect(old_rows, at)),
           "refused: the inverse's text differs")
    expect("refused: an expected line that names a removed one",
           compare(with_expect(rows, with_expect(rows, 0)[0].split("\n").index(f"    invariant {_KEEP}") + 1),
                   with_expect(old_rows, at)), "refused: an expected error")
    new = _pair(old_rows[:1] + [_KEEP] + old_rows[1:])
    out, om, done = apply(new[0], new[1], old[0])
    expect("map lines", "same" if (out, om) == old else "differs", "same")
    expect("count", str(dict(done)), "{'added': 1}")
    for p in problems:
        print(f"FAIL {p}")
    print("self-test: " + ("ok" if not problems else f"{len(problems)} failed"))
    return 1 if problems else 0


def main() -> int:
    args = sys.argv[1:]
    if args == ["--test"]:
        return self_test()
    listing = out = None
    for flag in ("--list", "--out"):
        if flag in args:
            i = args.index(flag)
            value = Path(args[i + 1])
            del args[i: i + 2]
            listing, out = (value, out) if flag == "--list" else (listing, value)
    if len(args) == 2 and Path(args[0]).is_dir() and Path(args[1]).is_dir():
        return compare_trees(Path(args[0]), Path(args[1]), listing, out)
    if len(args) != 3 or not Path(args[0]).is_file() or not Path(args[2]).is_file():
        print(__doc__, file=sys.stderr)
        return 2
    x, y, base = (Path(a) for a in args)
    try:
        text, om, done = apply(norm(x.read_text()), read(Path(str(x) + ".map")), norm(base.read_text()))
    except Refused as e:
        print(f"refused: {e}", file=sys.stderr)
        return 1
    write(y, (text, om))
    print(f"undone: added conjuncts {done['added']}, widened guards {done['widened']}, ghost lines {done['ghost']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
