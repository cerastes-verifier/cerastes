#!/usr/bin/env python3
"""unowned.py NEW_TREE BASE_TREE [--list FILE] | unowned.py IN.vpr OUT.vpr | unowned.py --test

The inverse of record 0078 item 10 Part W's lowering, for the proof that a program's Viper changed only as the item says.
Given a `.vpr` and its `.map` of the build with Part W it gives back the text and the map of the build before:

  - a written `owns` atom's amounts over a `const` leaf, `aw_v<t> := perm(Q.v_S)` and `aw_d<t> := perm(Q.d_S)`, become `write`;
  - the entry's two `perm(Q.v_S) >= (write / 2)` rows become `== write` rows; the back edge's two added rows go;
  - the hold invariant at a place, `... (Q == R) ==> ((kv >= (write / 2)) && (kd >= (write / 2)))`, becomes `== write`;
  - a `const` array part loses its two amounts, its rows `(aw_av >= (write / 2)) && (aw_ad >= (write / 2))`, the amount in
    each `acc`, the invariant that states both amounts positive and the kept values under `aw_av < write`;
  - the pointer locals at which such an atom is rooted, and a type word that stands only for them, leave the method's
    `cerastes:const-leaves` head.

It changes only these exact shapes, and only for a leaf that the head's `cerastes:const-leaves` word calls `const`.  It
stops with an error on a shape that it does not know.  It is a proof tool, not a filter."""

from __future__ import annotations

import re
import sys
from pathlib import Path

SHARE = "(write / 2)"
CHECKOUT = re.compile(r"/[^\s\"]*?/\.claude/worktrees/[^/\s]+(?:/build/m4.8/s[0-9]+/[A-Za-z0-9_-]+-wt)?/")
ID = r"[A-Za-z_][A-Za-z0-9_]*"
METHOD = re.compile(rf"^method ({ID})\(")
AMOUNT = re.compile(rf"^(\s*)(aw_([vd])(\d+__\d+)) := perm\((.*)\.\3_({ID})\)$")
ARR_AMOUNT = re.compile(rf"^(\s*)(aw_a([vd])(\d+__\d+)) := perm\((.*)\.\3_({ID})\)$")
ARR_VAR = re.compile(r"^\s*var aw_a[vd](\d+__\d+): Perm$")
TYPE_WORD = re.compile(rf"^({ID})=(\d+(?:_\d+)*:{ID}(?:,\d+(?:_\d+)*:{ID})*)$")
ROOT_WORD = re.compile(rf"^({ID}):({ID})$")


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
    """The operands of `op` at parenthesis depth 0."""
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


def guarded(s: str) -> tuple[str | None, str]:
    """`G ==> C` gives (G, C); anything else (None, s)."""
    parts = top_split(s, " ==> ")
    return (parts[0], parts[1]) if len(parts) == 2 else (None, s)


def leaf_of(slot: str) -> tuple[str, list[int]]:
    """`loc(member(loc(member(R, a), 0), b), 0)` gives (R, [a, b])."""
    path: list[int] = []
    while True:
        m = re.match(rf"^loc\(member\((.*), (\d+)\), 0\)$", slot)
        if not m:
            break
        slot = m.group(1)
        path.insert(0, int(m.group(2)))
    if not path or not re.match(rf"^{ID}$", slot):
        raise Refused(f"a receiver that is not a member chain from a variable: {slot[:80]!r}")
    return slot, path


class Head:
    """The `cerastes:const-leaves` section of a method's head line."""

    def __init__(self, line: str) -> None:
        self.line = line
        self.name = METHOD.match(line).group(1)
        self.types: dict[str, set[tuple[str, str]]] = {}
        self.type_words: dict[str, str] = {}
        self.roots: list[tuple[str, str]] = []
        self.tokens: list[str] = []
        self.start = line.find(" // cerastes:const-leaves ")
        self.rest = ""
        if self.start < 0:
            return
        words = line[self.start + len(" // cerastes:const-leaves "):].split(" ")
        k = next((i for i, w in enumerate(words) if w.startswith("cerastes:")), len(words))
        self.rest = " ".join(words[k:])
        for w in words[:k]:
            t, r = TYPE_WORD.match(w), ROOT_WORD.match(w)
            if t:
                self.types[t.group(1)] = {tuple(x.split(":")) for x in t.group(2).split(",")}
                self.type_words[t.group(1)] = w
            elif r:
                self.roots.append((r.group(1), r.group(2)))
            else:
                raise Refused(f"a word of the const-leaves head that is neither a type's nor a root's: {w!r}")

    def type_of(self, root: str) -> str:
        """The structure type of the object at `root`: a root word, or the witness entry of the variable or parameter."""
        names = [root] + ([re.sub(r"^v_", "p_", root)] if root.startswith("v_") else [])
        found = {t for r, t in self.roots if r == root}
        for n in names:
            found |= set(re.findall(rf"(?<![A-Za-z0-9_]){n}=({ID})(?![A-Za-z0-9_=:,])", self.line))
        if len(found) != 1:
            raise Refused(f"`{self.name}`: the head does not give one structure type for `{root}`: {sorted(found)}")
        return found.pop()

    def is_const(self, slot: str, sfx: str) -> bool:
        root, path = leaf_of(slot)
        t = self.type_of(root)
        if t not in self.types:
            raise Refused(f"`{self.name}`: no const-leaves word for the type `{t}`")
        return ("_".join(map(str, path)), sfx) in self.types[t]

    def without_roots(self) -> str:
        """The head line of the build before: no root word, and no type word that only a root word put there."""
        if not self.roots:
            return self.line
        outside = self.line[:self.start] + " " + self.rest
        keep = []
        for t, w in self.type_words.items():
            rooted = any(rt == t for _, rt in self.roots)
            stands = self.name in (f"alloc_{t}", f"fz_carr_{t}", f"alloc_arr_{t}") or re.search(
                rf"={t}(?![A-Za-z0-9_])", outside)
            if stands or not rooted:
                keep.append(w)
        if keep:
            tail = " ".join(keep + ([self.rest] if self.rest else []))
            return self.line[:self.start] + " // cerastes:const-leaves " + tail
        return self.line[:self.start] + (" // " + self.rest if self.rest else "")


def scalar_part(head: Head, block: list[str], drop: set[int], change: dict[int, str]) -> set[str]:
    """The `const` scalar leaves of written `owns` atoms in one method.  Returns the root variables used."""
    amounts: dict[str, dict[str, tuple[int, str, str]]] = {}
    for i, line in enumerate(block):
        m = AMOUNT.match(line)
        if m:
            _, _, f, tag, slot, sfx = m.groups()
            if f in amounts.setdefault(tag, {}):
                raise Refused(f"`{head.name}`: `aw_{f}{tag}` assigned from `perm` twice")
            amounts[tag][f] = (i, slot, sfx)

    def row(i: int, rel: str) -> tuple[str | None, str, str, str] | None:
        """(guard, field, slot, sfx) of an `assert [G ==>] perm(Q.f_S) <rel>` row."""
        s = block[i].strip()
        if not s.startswith("assert "):
            return None
        g, c = guarded(s[len("assert "):])
        c = unparen(c) if g is not None else c
        m = re.match(rf"^perm\((.*)\.([vd])_({ID})\) {rel}$", c)
        return None if not m else (g, m.group(2), m.group(1), m.group(3))

    share = re.escape(f">= {SHARE}")
    # a share row of a cell that no written atom takes its amounts of is another rule's (a contract, a call) and stays
    taken = {(slot, sfx) for p in amounts.values() for _, slot, sfx in p.values()}
    pairs: list[tuple[int, str, str]] = []
    i = 0
    while i < len(block):
        a = row(i, share)
        if a is None or (a[2], a[3]) not in taken:
            i += 1
            continue
        b = row(i + 1, share) if i + 1 < len(block) else None
        if a[1] != "v" or b is None or b[1] != "d" or (a[0], a[2], a[3]) != (b[0], b[2], b[3]):
            raise Refused(f"`{head.name}`: a share row without its twin: {block[i].strip()[:100]!r}")
        pairs.append((i, a[2], a[3]))
        i += 2
    const: dict[str, tuple[str, str]] = {}
    seen_entry: set[str] = set()
    for i, slot, sfx in pairs:
        tag = None
        for j in range(i + 2, min(i + 8, len(block))):
            m = re.search(rf"\(\(aw_v(\d+__\d+) > none\) && \(aw_d\1 > none\)\)$", block[j])
            if m:
                tag = m.group(1)
                break
        if tag is None or tag not in amounts:
            continue  # not in a written atom's checks: the comparison with the build before says whether it was there
        for f in ("v", "d"):
            if f not in amounts[tag] or amounts[tag][f][1:] != (slot, sfx):
                raise Refused(f"`{head.name}`: the amounts of `aw_{tag}` are not taken of the row's cell {slot}.{f}_{sfx}")
        if not head.is_const(slot, sfx):
            raise Refused(f"`{head.name}`: a share row for a leaf that is not `const`: {slot}.{sfx}")
        const[tag] = (slot, sfx)
        back = i >= 2 and all(re.match(rf"^assert .*perm\({re.escape(slot)}\.{f}_{sfx}\) >= aw_{f}{tag}\)?$",
                                       block[i - 2 + k].strip()) for k, f in enumerate("vd"))
        if back:
            drop.update((i, i + 1))
        else:
            seen_entry.add(tag)
            for k in (i, i + 1):
                change[k] = block[k].replace(f">= {SHARE}", "== write")
    for i, line in enumerate(block):
        m = re.match(rf"^\s*assert .*perm\(.*\)\.[v]_{ID}\) >= aw_v(\d+__\d+)\)?$", line)
        if m and m.group(1) in const and not any(p == i + 2 for p, _, _ in pairs):
            raise Refused(f"`{head.name}`: a back edge of a `const` leaf without its share rows: {line.strip()[:100]!r}")
    for tag, (slot, sfx) in const.items():
        if tag not in seen_entry:
            raise Refused(f"`{head.name}`: the atom `aw_{tag}` has no share rows at the loop's entry")
        for f in "vd":
            k, _, _ = amounts[tag][f]
            change[k] = block[k].split(" := ")[0] + " := write"
    slots = {s for s, _ in const.values()}
    for i, line in enumerate(block):
        s = line.strip()
        if not s.startswith("invariant "):
            continue
        g, c = guarded(s[len("invariant "):])
        m = re.match(rf"^\(\(kv_({ID}) >= \(write / 2\)\) && \(kd_\1 >= \(write / 2\)\)\)$", c)
        if not m or g is None:
            continue
        last = top_split(unparen(g), " && ")[-1]
        eq = top_split(unparen(last), " == ")
        if len(eq) != 2 or eq[0] not in slots:
            continue
        change[i] = line.replace(f"kv_{m.group(1)} >= {SHARE}", f"kv_{m.group(1)} == write").replace(
            f"kd_{m.group(1)} >= {SHARE}", f"kd_{m.group(1)} == write")
    return {leaf_of(s)[0] for s in slots}


def array_part(head: Head, block: list[str], drop: set[int], change: dict[int, str]) -> set[str]:
    """The `const` array parts of written `owns` atoms in one method.  Returns the root variables used."""
    parts: dict[str, dict[str, tuple[int, str, str]]] = {}
    for i, line in enumerate(block):
        m = ARR_AMOUNT.match(line)
        if m:
            _, _, f, tag, first, sfx = m.groups()
            if f in parts.setdefault(tag, {}):
                raise Refused(f"`{head.name}`: `aw_a{f}{tag}` assigned twice")
            parts[tag][f] = (i, first, sfx)
    roots: set[str] = set()
    for tag, p in parts.items():
        if set(p) != {"v", "d"} or p["v"][1:] != p["d"][1:]:
            raise Refused(f"`{head.name}`: the two amounts of the part `{tag}` differ")
        first, sfx = p["v"][1], p["v"][2]
        if not head.is_const(first, sfx):
            raise Refused(f"`{head.name}`: a `const` array part's amounts for a member that is not `const`: {first}")
        roots.add(leaf_of(first)[0])
        for f in "vd":
            drop.add(p[f][0])
        decls = [i for i, x in enumerate(block) if re.match(rf"^\s*var aw_a[vd]{tag}: Perm$", x)]
        if len(decls) != 2:
            raise Refused(f"`{head.name}`: the part `{tag}` does not have two declarations")
        drop.update(decls)
        member = first[len("loc("):-len(", 0)")]
        slot = f"loc({member}, k)"
        row = f"(aw_av{tag} >= {SHARE}) && (aw_ad{tag} >= {SHARE})"
        quant = rf"forall k: Int :: \{{ {re.escape(slot)} \}} \(\(0 <= k\) && \(k < \d+\)\) ==> "
        rows = [i for i, x in enumerate(block) if x.strip() == f"assert {row}"]
        if not rows:
            raise Refused(f"`{head.name}`: the part `{tag}` has no share row")
        covered: set[int] = set()
        for i in rows:
            for k, f in enumerate("vd"):
                j = i + 1 + k
                if j >= len(block) or not re.match(
                        rf"^assert {quant}acc\({re.escape(slot)}\.{f}_{sfx}, aw_a{f}{tag}\)$", block[j].strip()):
                    raise Refused(f"`{head.name}`: the part `{tag}`'s share row is not followed by its two `acc` rows")
                covered.add(j)
                change[j] = block[j].replace(f", aw_a{f}{tag})", ")")
            drop.add(i)
        positive = f"(aw_av{tag} > none) && (aw_ad{tag} > none)"
        stated, held, kept = 0, set(), 0
        for i, line in enumerate(block):
            s = line.strip()
            if s.startswith("assert ") and re.search(rf"acc\([^()]*(\([^()]*\))*[^()]*, aw_a[vd]{tag}\)", s):
                if i not in covered:
                    raise Refused(f"`{head.name}`: an `acc` row of the part `{tag}` with no share row before it")
            if not s.startswith("invariant "):
                continue
            body = s[len("invariant "):]
            g, c = guarded(body)
            if (g is None and body == positive) or (g is not None and c == f"({positive})"):
                stated += 1
                drop.add(i)
                continue
            m = re.search(rf"==> \({quant}acc\({re.escape(slot)}\.(?P<f>[vd])_{sfx}, aw_a(?P=f){tag}\)\)$", " ==> " + body) \
                or re.match(rf"^{quant}acc\({re.escape(slot)}\.(?P<f>[vd])_{sfx}, aw_a(?P=f){tag}\)$", body)
            if m:
                held.add(m.group(1))
                change[i] = line.replace(f", aw_a{m.group(1)}{tag})", ")")
                continue
            if g is not None and f"(aw_av{tag} < write)" in unparen(g).split(" && ") + [g]:
                if f"{slot}.v_{sfx} == old[" not in c:
                    raise Refused(f"`{head.name}`: a guard `aw_av{tag} < write` that does not keep the part's values")
                kept += 1
                drop.add(i)
        # the kept values stand once, in one of two forms, unless the loop moves the pointer
        root = leaf_of(first)[0]
        loop = next((i for i in range(p["d"][0], len(block)) if block[i].strip().startswith("while ")), len(block))
        moved = any(re.match(rf"^\s*{root} := ", x) for x in block[loop:])
        plain = sum(1 for i, x in enumerate(block) if x.strip().startswith("invariant ") and i not in drop
                    and f"{slot}.v_{sfx} == old[" in x)
        # a call of the loop may take the part and not restate it, and then the text keeps no value of it
        called = any(re.match(rf"^\s*(?:{ID}(?:, {ID})* := )?f_{ID}\(", x) for x in block[loop:])
        if kept + plain > (0 if moved else 1) or (kept + plain == 0 and not moved and not called):
            raise Refused(f"`{head.name}`: the part `{tag}` keeps its values {kept + plain} times")
        if stated != 1 or held != {"v", "d"}:
            raise Refused(f"`{head.name}`: the invariants of the part `{tag}`: positive {stated}, held {sorted(held)}, "
                          f"kept {kept}")
    for i, line in enumerate(block):
        if i not in drop and re.search(r"(?<![A-Za-z0-9_])aw_a[vd]\d", change.get(i, line)):
            raise Refused(f"`{head.name}`: an amount of a `const` array part left in: {line.strip()[:100]!r}")
    return roots


def inverse(lines: list[str]) -> tuple[list[str], list[int]]:
    """The text of the build before, and for each of its lines the input line (1-based) it comes from."""
    drop: set[int] = set()
    change: dict[int, str] = {}
    starts = [i for i, x in enumerate(lines) if METHOD.match(x)]
    for n, a in enumerate(starts):
        b = starts[n + 1] if n + 1 < len(starts) else len(lines)
        head = Head(lines[a])
        block = lines[a:b]
        d: set[int] = set()
        c: dict[int, str] = {}
        used = scalar_part(head, block, d, c) | array_part(head, block, d, c)
        for root, _ in head.roots:
            if root not in used:
                raise Refused(f"`{head.name}`: a root word `{root}` with no written atom over a `const` leaf at it")
        if head.without_roots() != head.line:
            c[0] = head.without_roots()
        drop.update(a + i for i in d)
        change.update({a + i: x for i, x in c.items()})
    out, origin = [], []
    for i, line in enumerate(lines):
        if i not in drop:
            out.append(change.get(i, line))
            origin.append(i + 1)
    return out, origin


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


def apply(vpr: str, mp: str | None) -> tuple[str, str | None]:
    lines = vpr.split("\n")
    out, origin = inverse(lines)
    om = None if mp is None else "\n".join(restore_map(mp.split("\n"), origin, len(lines)))
    return "\n".join(out), om


def norm(text: str) -> str:
    return CHECKOUT.sub("W/", text)


def read(path: Path) -> str | None:
    return norm(path.read_text()) if path.exists() else None


def compare(new: tuple[str, str | None], base: tuple[str, str | None]) -> str:
    """`identical`, `restored`, or the reason why the pair is refused."""
    if new == base:
        return "identical"
    try:
        out, om = apply(*new)
    except Refused as e:
        return f"refused: {e}"
    if out != base[0]:
        x, y = out.split("\n"), base[0].split("\n")
        first = next((i + 1 for i, (p, q) in enumerate(zip(x, y)) if p != q), min(len(x), len(y)) + 1)
        return f"refused: the inverse's text differs from the base's from line {first}"
    if om != base[1]:
        return "refused: the inverse's map differs from the base's"
    return "restored"


def compare_trees(new: Path, base: Path, listing: Path | None) -> int:
    def walk(root: Path) -> set[str]:
        return {p.relative_to(root).as_posix() for p in root.rglob("*.vpr")}

    a, b = walk(new), walk(base)
    counts: dict[str, list[str]] = {"identical": [], "restored": [], "failed": []}
    for rel in sorted(a & b):
        got = compare((read(new / rel), read(new / (rel + ".map"))), (read(base / rel), read(base / (rel + ".map"))))
        if got in counts:
            counts[got].append(rel)
        else:
            counts["failed"].append(f"{rel}: {got}")
    print(f"{len(a & b)} programs in both trees: identical {len(counts['identical'])}, restored by the inverse "
          f"{len(counts['restored'])}, failed {len(counts['failed'])}; only in new {len(a - b)}, only in base {len(b - a)}")
    for x in counts["failed"][:40]:
        print(f"  FAIL {x}")
    if listing is not None:
        listing.write_text("".join(f"{r}\n" for r in counts["restored"]))
    return 1 if counts["failed"] else 0


# --- the self-test -------------------------------------------------------------------------------------------------

_SC = "loc(member(v_c__1, 0), 0)"
_SD = "loc(member(v_c__1, 1), 0)"
_AR = "loc(member(v_c__1, 2), 0)"
_AK = "loc(member(v_c__1, 2), k)"
_Q = f"forall k: Int :: {{ {_AK} }} ((0 <= k) && (k < 3)) ==> "
_G = "(t__4 != null)"


def _sample(new: bool) -> str:
    """A method with a loop whose invariant owns a structure with a `const` leaf, another leaf and a `const` array, in the
    build before and in the build with Part W."""
    head = "method f__0() returns (res: Int)"
    if new:
        head += " // cerastes:const-leaves struct_0_w=0:int,2:int v_c__1:struct_0_w"
    share = f">= {SHARE}"
    lines = [head, "{"]
    if new:
        lines += ["  var aw_av0__0: Perm", "  var aw_ad0__0: Perm"]
    lines += [f"  aw_v0__0 := perm({_SC}.v_int)" if new else "  aw_v0__0 := write",
              f"  aw_d0__0 := perm({_SC}.d_int)" if new else "  aw_d0__0 := write",
              "  aw_v1__0 := write", "  aw_d1__0 := write"]
    lines += [f"  assert perm({_SC}.v_int) {share if new else '== write'}",
              f"  assert perm({_SC}.d_int) {share if new else '== write'}",
              "  assert ((aw_v0__0 > none) && (aw_d0__0 > none))",
              f"  assert perm({_SD}.v_int) == write", f"  assert perm({_SD}.d_int) == write",
              "  assert ((aw_v1__0 > none) && (aw_d1__0 > none))"]
    if new:
        lines += [f"  aw_av0__0 := perm({_AR}.v_int)", f"  aw_ad0__0 := perm({_AR}.d_int)",
                  f"  assert (aw_av0__0 >= {SHARE}) && (aw_ad0__0 >= {SHARE})"]
    am_v, am_d = (", aw_av0__0", ", aw_ad0__0") if new else ("", "")
    lines += [f"  assert {_Q}acc({_AK}.v_int{am_v})", f"  assert {_Q}acc({_AK}.d_int{am_d})"]
    hold = f"((kv_p_m0__0 {share}) && (kd_p_m0__0 {share}))" if new else "((kv_p_m0__0 == write) && (kd_p_m0__0 == write))"
    lines += ["  while (b)", f"    invariant ({_G} && ({_SC} == loc(member(v_a, 0), 0))) ==> {hold}"]
    if new:
        lines += [f"    invariant {_G} ==> ((aw_av0__0 > none) && (aw_ad0__0 > none))"]
    lines += [f"    invariant {_G} ==> ({_Q}acc({_AK}.v_int{am_v}))",
              f"    invariant {_G} ==> ({_Q}acc({_AK}.d_int{am_d}))"]
    if new:
        lines += [f"    invariant ({_G} && (aw_av0__0 < write)) ==> ({_Q}({_AK}.v_int == old[lh_0]({_AK}.v_int)))"]
    lines += ["  {", f"    assert perm({_SC}.v_int) >= aw_v0__0", f"    assert perm({_SC}.d_int) >= aw_d0__0"]
    if new:
        lines += [f"    assert perm({_SC}.v_int) {share}", f"    assert perm({_SC}.d_int) {share}"]
    lines += ["    assert ((aw_v0__0 > none) && (aw_d0__0 > none))",
              f"    assert perm({_SD}.v_int) >= aw_v1__0", f"    assert perm({_SD}.d_int) >= aw_d1__0",
              "    assert ((aw_v1__0 > none) && (aw_d1__0 > none))"]
    if new:
        lines += [f"    assert (aw_av0__0 >= {SHARE}) && (aw_ad0__0 >= {SHARE})"]
    lines += [f"    assert {_Q}acc({_AK}.v_int{am_v})", f"    assert {_Q}acc({_AK}.d_int{am_d})", "  }", "}", ""]
    return "\n".join(lines)


def _map(vpr: str, needle: str) -> str:
    """A map with a row on every `assert` line that names `needle`."""
    return "".join(f"{i}\tassert.failed\tpermission\tt.c\t1\t1\tm {line.split(' ', 1)[-1][:0]}{needle}\n"
                   for i, line in enumerate(vpr.split("\n"), 1) if line.strip().startswith("assert perm(" + needle))


def self_test() -> int:
    new, base = _sample(True), _sample(False)
    nm, bm = _map(new, _SD), _map(base, _SD)
    problems = []

    def expect(name: str, got: str, want: str) -> None:
        if not got.startswith(want):
            problems.append(f"{name}: wanted {want!r}, got {got!r}")
        else:
            print(f"ok  {name}: {got}")

    expect("round trip", compare((new, nm), (base, bm)), "restored")
    expect("identical", compare((base, bm), (base, bm)), "identical")
    changed = new.replace(f"    assert perm({_SD}.v_int) >= aw_v1__0", f"    assert perm({_SD}.v_int) > none")
    expect("one more changed line", compare((changed, nm), (base, bm)), "refused")
    other = new.replace("struct_0_w=0:int,2:int", "struct_0_w=2:int")
    expect("a row for a leaf that is not const", compare((other, nm), (base, bm)), "refused")
    lines = new.split("\n")
    added = [i for i, x in enumerate(lines) if "aw_a" in x or x.strip().endswith(f">= {SHARE}")]
    for i in added:
        text = "\n".join(lines[:i] + lines[i + 1:])
        expect(f"line {i + 1} dropped", compare((text, None), (base, None)), "refused")
    moved = new.replace(" v_c__1:struct_0_w", " v_c__1:struct_0_w v_d__2:struct_0_w")
    expect("a root word with no atom", compare((moved, nm), (base, bm)), "refused")
    expect("a map row changed", compare((new, nm.replace("t.c", "u.c")), (base, bm)), "refused")
    for p in problems:
        print(f"FAIL {p}")
    print("self-test: " + ("ok" if not problems else f"{len(problems)} failed"))
    return 1 if problems else 0


def main() -> int:
    args = sys.argv[1:]
    if args == ["--test"]:
        return self_test()
    listing = None
    if "--list" in args:
        i = args.index("--list")
        listing = Path(args[i + 1])
        del args[i: i + 2]
    if len(args) != 2:
        print(__doc__, file=sys.stderr)
        return 2
    x, y = Path(args[0]), Path(args[1])
    if x.is_dir() and y.is_dir():
        return compare_trees(x, y, listing)
    if not x.is_file() or y.is_dir():
        print("usage: two directories, or an input file and an output file", file=sys.stderr)
        return 2
    try:
        out, om = apply(x.read_text(), read(Path(str(x) + ".map")))
    except Refused as e:
        print(f"refused: {e}", file=sys.stderr)
        return 1
    y.write_text(out)
    if om is not None:
        Path(str(y) + ".map").write_text(om)
    return 0


if __name__ == "__main__":
    sys.exit(main())
