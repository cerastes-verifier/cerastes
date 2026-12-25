#!/usr/bin/env python3
"""cmpspike.py (--cerastes BIN | --enc DIR) [--out DIR] [name ...]: the encoder's Viper of a planning program against the planning's `vpr/<name>.kw.vpr` (tools/kw.py), ghost names apart; every
difference with the point of spikes.md's "Where the tools' Viper differs from the plan's section 2" that explains it, or as UNEXPLAINED.  --cerastes makes the encoder's files (the regeneration hook,
no Silicon) under --out (default build/s14/s2/edg-backend/spike-enc); --enc reads DIR/<name>.vpr.  Without names: every planning program with a kw file but the K2 ones (b*: Part F).  Exits 1 on an
unexplained difference.

`w_r` (question 1417, added after kw.py's files): its declaration, reset and `w_r := true` are taken out, and `w_r && ` is taken off a give-back's guard.

--k2 (the walks over a user's predicate, b1_count and b2_push_all): the encoder's files (--enc DIR, or --cerastes on the programs of --k2src, default part-f-rows/) against the planning's `vpr/<name>.kw.vpr`
(tools/kw2.py) and against il-analyst-L's table T-O target `--target DIR` (il-analyst-l/target/<name>.kw.vpr).  Predicates and functions are compared as a set; the method bodies line by line, after a
normalization whose every step is counted and named (see `K2Side`); what is left is a difference with a label, or UNEXPLAINED.

Taken out of both sides before the line comparison, each then compared as a set or counted: the wrapper predicates (their text must be equal), the ghost declarations, the `w_x := null` resets
(points 2 and 10), the rows before the step (point 8), the bodies of the give-backs (each body of the encoder must be one of kw's).  A give-back, the K1 row (keyed by the pointers it compares) and the
end rows stand in the comparison as one line each.  Beyond spikes.md: the link row (record 0077 item 5; counted per step, unwand.py proves its form, place and links), the wrapper row at a walk's own back
edge (item 6), one backstop row per wand shape and wrapper at an end where kw.py writes one per walk (item 6).  Positions are in the map, and the planning's files have none: not compared.
"""
from __future__ import annotations

import difflib
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from unwand import parse, Node  # noqa: E402

W = Path(__file__).resolve().parents[4]
PLAN = W / "internal/pending/s14/planning"
HOOK = "--cerastes_verify_selftest=silicon_timeout"
WAND = r"acc\((PW_\w+)\((\w+)\), write\) --\* acc\((PW_\w+)\((\w+)\), write\)"


def rename(s: str) -> str:
    return re.sub(r"\bw_([hpcr]|g\d+|n\d+)(?:_\d+|[A-Z])?\b", r"w_\1", s)


class Side:
    def __init__(self, path: Path):
        self.lines = [rename(l) for l in path.read_text().split("\n")]
        self.items: list[tuple[str, int]] = []  # (text, line index)
        self.wrappers: list[str] = []
        self.decls = 0
        self.resets = 0
        self.steprows = 0
        self.links = 0
        self.steps = 0
        self.bodies: list[list[str]] = []
        self.ran = 0
        for node in parse(self.lines):
            self.put(node)

    def flat(self, nodes: list[Node]) -> list[str]:
        return [self.lines[i].strip() for n in nodes for i in n.lines()]

    def add(self, text: str, idx: int) -> None:
        self.items.append((text, idx))

    def put(self, node: Node) -> None:
        s = node.text
        if node.kids is None and re.fullmatch(r"var w_r: Bool|w_r := (?:false|true)", s):
            self.ran += 1
            return
        s, guards = re.subn(r"^if \(w_r && \((.*)\)\) \{$", r"if (\1) {", s)
        self.ran += guards
        if node.kids is not None and re.fullmatch(r"predicate PW_\w+\(\w+: Ref\) \{", s):
            self.wrappers.append("\n".join(self.flat([node])))
            if self.items and self.items[-1][0] == "":
                self.items.pop()
            return
        if re.fullmatch(r"var w_[hpc]: Ref", s):
            self.decls += 1
            return
        if re.fullmatch(r"w_[hpc] := null", s):
            self.resets += 1
            return
        if node.kids is None:
            m = re.fullmatch(r"assert perm\(" + WAND + r"\) == none", s)
            if m:
                return self.add("@endperm", node.idx)
            m = re.fullmatch(r"assert forperm a: Ref, b: Ref \[acc\(PW_\w+\(a\), write\) --\* acc\(PW_\w+\(b\), write\)\] :: (.*)", s)
            if m:
                tail = m.group(1)
                if tail == "false":
                    return self.add("@endfalse", node.idx)
                if tail == "(a == w_c) && (b == w_h)":
                    return self.add("@endexempt", node.idx)
                return self.add(s, node.idx)
            if re.fullmatch(r"assert forperm x: Ref \[PW_\w+\(x\)\] :: false", s):
                return self.add("@wrapperrow", node.idx)
            m = re.fullmatch(r"assert (.*\bw_h != null\b.*) ==> \(perm\(PL_\w+\(w_h\)\) < write\)", s)
            if m:
                pointers = sorted(set(re.findall(r"(?:w_h [!=]= |[!=]= )(\w+)", m.group(1))) - {"w_h"})
                return self.add("@k1row " + ",".join(pointers), node.idx)
            return self.add(s, node.idx)
        if re.fullmatch(r"if \(perm\(" + WAND + r"\) > none\) \{", s):
            self.bodies.append(self.flat(node.kids))
            return self.add("@giveback", node.idx)
        if re.fullmatch(r"if \(\w+ != w_p\) \{", s):
            packages = [k for k in node.kids if k.kids is not None and k.text.startswith("package ")]
            others = [k for k in node.kids if k not in packages]
            self.steprows += len(self.flat(others))
            self.links += sum(1 for k in others if k.kids is None and re.fullmatch(r"assert \(w_p != null\) && .*", k.text))
            self.steps += bool(packages)
            if not packages:
                return
            self.add(s, node.idx)
            for k in packages:
                self.put(k)
            return self.add("}", node.close)
        self.add(s, node.idx)
        for k in node.kids:
            self.put(k)
        self.add("}", node.close)


ENDS = {"@endperm", "@endexempt", "@endfalse", "@wrapperrow"}


def is_row(t: str) -> bool:
    return t in ENDS or t.startswith("@k1row")


def end_lists(xs: list[str], mark: str) -> int:
    """The runs of end rows that hold `mark`: the number of places (an end, a back edge) that have such a row."""
    n, inside, has = 0, False, False
    for t in xs + [""]:
        if t in ENDS or t.startswith("@k1row"):
            inside, has = True, has or t == mark
        else:
            n += inside and has
            inside, has = False, False
    return n


def classify(name: str, enc: list[str], kw: list[str], after: str, before: str) -> str:
    both = enc + kw
    if enc == ["@wrapperrow"] and not kw and "(a == " in before and "forperm a: Ref, b: Ref" in before:
        return "record item 6: the wrapper row at the walk's own back edge (kw.py writes none; no spikes.md point)"
    if enc and kw and set(kw) <= {"@endperm", "@endexempt", "@wrapperrow"} and set(enc) <= {"@endfalse", "@wrapperrow"}:
        return "point 1 (K1's end rows: kw exempts `w_c`, item 6 writes `:: false`)"
    if not enc and set(kw) <= {"@endperm", "@endexempt"}:
        return "point 1 (K1's end rows)"
    if both and all(is_row(t) for t in both):
        if not kw and ("label" in after or "@" in after):
            return "point 9 (the backstops at an enclosing back edge) or 4/10 (where the K1 row of a nested walk stands)"
        return "points 4 and 10 (where the rows of a nested walk stand)"
    if both and set(both) <= {"@giveback"}:
        side = "only in kw (it writes one before every method-level fold on demand)" if kw else "only in the encoder (item 7's place or a jump's)"
        return f"point 3 (or 9 for a `return`): a give-back {side}"
    if not kw and any(t.startswith("package ") for t in enc) and any(t.startswith("w_c := ") for t in enc) and (after.startswith("goto ") or after == "}"):
        return "point 7 (the step before the `break` of a `for (;;)`, which kw.py takes for the loop's test)"
    return "UNEXPLAINED"


def compare(name: str, enc_path: Path) -> int:
    kw_path = PLAN / f"vpr/{name}.kw.vpr"
    enc, kw = Side(enc_path), Side(kw_path)
    a, b = [t for t, _ in enc.items], [t for t, _ in kw.items]
    out: list[str] = []
    unexplained = 0
    if sorted(enc.wrappers) != sorted(kw.wrappers):
        unexplained += 1
        out.append(f"UNEXPLAINED the wrapper predicates differ: encoder {enc.wrappers} kw {kw.wrappers}")
    for body in enc.bodies:
        if body not in kw.bodies and kw.bodies:
            unexplained += 1
            near = max(kw.bodies, key=lambda x: difflib.SequenceMatcher(None, x, body, autojunk=False).ratio())
            d = [l for l in difflib.unified_diff(near, body, "kw", "encoder", lineterm="", n=0)][:8]
            out.append("UNEXPLAINED a give-back body that kw has not: " + " | ".join(x[:120] for x in d))
            break
    # the rows and give-backs as sets: a line's place may differ, one that the encoder lacks is never explained by a place
    k1 = lambda xs: sorted(t for t in xs if t.startswith("@k1row"))
    missing = []
    # point 10: a nested walk's K1 row stands at the enclosing back edge, over the invariant's own local (`v_h` for the parameter `p_h`), not at the function's end
    nested = any(t.startswith("@k1row") and enc.lines[i].startswith("    ") for t, i in enc.items)
    norm1 = lambda xs: [re.sub(r"\b[pv]_(\w+)", r"\1", t) for t in xs]
    if k1(a) != k1(b) and not (nested and norm1(k1(a)) == norm1(k1(b))):
        missing.append(f"the K1 rows differ: encoder {k1(a)} kw {k1(b)}")
    if end_lists(a, "@wrapperrow") < end_lists(b, "@wrapperrow"):
        missing.append(f"wrapper rows at {end_lists(a, '@wrapperrow')} places, kw has them at {end_lists(b, '@wrapperrow')}")
    if end_lists(a, "@endfalse") + end_lists(a, "@endexempt") < end_lists(b, "@endexempt"):
        missing.append(f"`:: false` wand rows at {end_lists(a, '@endfalse')} places, kw has them at {end_lists(b, '@endexempt')}")
    if enc.links != enc.steps:
        missing.append(f"{enc.links} link rows for {enc.steps} steps")
    if b and enc.bodies == [] and kw.bodies:
        missing.append("no give-back at all")
    for m in missing:
        unexplained += 1
        out.append("UNEXPLAINED " + m)
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        why = classify(name, a[i1:i2], b[j1:j2], a[i2] if i2 < len(a) else "", a[i1 - 1] if i1 else "")
        unexplained += why.startswith("UNEXPLAINED")
        at = enc.items[i1][1] + 1 if i1 < len(enc.items) else len(enc.lines)
        kat = kw.items[j1][1] + 1 if j1 < len(kw.items) else len(kw.lines)
        out.append(f"{why}: encoder line {at} {[x[:70] for x in a[i1:i2][:3]]}{' ...' if i2 - i1 > 3 else ''} / kw line {kat} {[x[:70] for x in b[j1:j2][:3]]}{' ...' if j2 - j1 > 3 else ''}")
    counts = f"`w_r` lines {enc.ran} (question 1417), give-backs {len(enc.bodies)}/{len(kw.bodies)}, resets {enc.resets}/{kw.resets} (points 2, 10), rows before the step {enc.steprows}/{kw.steprows} (point 8), link rows {enc.links} for {enc.steps} step(s), ghost decls {enc.decls}/{kw.decls} (encoder/kw)"
    print(f"== {name}: {len(out)} difference(s), {unexplained} unexplained; {counts}")
    for line in out:
        print("   " + line)
    return unexplained


# ---- K2 (walks over a user's predicate) -------------------------------------------------------------------------------------------------------------

TOK = re.compile(r"--\*|==>|<==>|:=|==|!=|<=|>=|&&|\|\||::|[\w.$]+|\S")


def tree(line: str) -> list:
    """The line as nested lists: a group `( ... )` or `[ ... ]` is ['(' or '[', items...]."""
    root: list = [""]
    stack = [root]
    for t in TOK.findall(line):
        if t in "([":
            g: list = [t]
            stack[-1].append(g)
            stack.append(g)
        elif t in ")]" and len(stack) > 1:
            stack.pop()
        else:
            stack[-1].append(t)
    return root


def render(g: list) -> str:
    out: list[str] = []
    for x in g[1:]:
        if isinstance(x, list):
            body = render(x)
            out.append("(" + body + ")" if x[0] == "(" else "[" + body + "]")
        else:
            out.append(x)
    return " ".join(out)


def is_range(x) -> bool:
    """`!((E < MIN) || (MAX < E))`, the overflow obligation as a conjunct."""
    if not (isinstance(x, list) and x[0] == "(" and len(x) == 3 and x[1] == "!"):
        return False
    d = x[2]
    return isinstance(d, list) and "||" in d and render(d).count("2147483647") == 1 and render(d).count("2147483648") == 1


KEYWORDS = ("assert", "invariant", "requires", "ensures", "if")


class Norm:
    """One expression line, normalized; what was taken off is counted by name."""

    def __init__(self):
        self.counts: dict[str, int] = {}

    def count(self, what: str) -> None:
        self.counts[what] = self.counts.get(what, 0) + 1

    def node(self, g: list) -> list:
        items = [self.node(x) if isinstance(x, list) else x for x in g[1:]]
        # `((c) ? 1 : 0) != 0`: a comparison as the lowering writes a clause condition
        k = 0
        while k + 2 < len(items):
            x = items[k]
            if items[k + 1 : k + 3] == ["!=", "0"] and isinstance(x, list) and x[0] == "(" and len(x) == 6 and x[2:] == ["?", "1", ":", "0"] and isinstance(x[1], list):
                self.count("`((c) ? 1 : 0) != 0` for `c` (a clause condition as an invariant writes a comparison)")
                items[k : k + 3] = [x[1]]
            k += 1
        # a group that holds one group is that group; a group `(x)` round one token is the token unless it is an argument list
        out: list = []
        for x in items:
            if isinstance(x, list) and x[0] == "(":
                while len(x) == 2 and isinstance(x[1], list) and x[1][0] == "(":
                    x = x[1]
                call = bool(out) and isinstance(out[-1], str) and re.fullmatch(r"[\w.$\]]+", out[-1]) and out[-1] not in KEYWORDS
                if len(x) == 2 and isinstance(x[1], str) and not call:
                    x = x[1]
            out.append(x)
        # `assert (c)` is `assert c`
        if len(out) == 2 and out[0] in KEYWORDS and isinstance(out[1], list) and out[1][0] == "(":
            out = [out[0], *out[1][1:]]
        if "::" in out:
            k = out.index("::") + 1
            out = out[:k] + self.chain(out[k:])
        else:
            out = self.chain(out)
        if len(out) == 1 and isinstance(out[0], list) and out[0][0] == "(" and g[0] == "(":
            out = out[0][1:]
        return [g[0], *out]

    def chain(self, items: list) -> list:
        """An `&&` chain of single operands (behind an optional keyword): nested chains are spliced, and the range conjunct of record 0077 item 11 is taken out."""
        head = items[:1] if items and items[0] in KEYWORDS else []
        rest = items[len(head) :]
        if len(rest) < 3 or len(rest) % 2 != 1 or any(x != "&&" for x in rest[1::2]) or any(x == "&&" for x in rest[0::2]):
            return items
        flat: list = []
        for x in rest[0::2]:
            if is_range(x):
                self.count("the range conjunct `!((e < MIN) || (MAX < e))` on a side of the wand (record 0077 item 11, table T-O)")
                continue
            if isinstance(x, list) and x[0] == "(" and len(x) >= 4 and len(x) % 2 == 0 and all(y == "&&" for y in x[2::2]):
                flat.extend(x[1::2])
                continue
            flat.append(x)
        joined: list = []
        for x in flat:
            if joined:
                joined.append("&&")
            joined.append(x)
        return head + joined

    def line(self, s: str) -> str:
        return render(self.node(tree(s))) if "(" in s or "&&" in s else s


class K2Side:
    """A K2 program's Viper: the top-level predicates and functions by name, and the method bodies with what record 0077 adds to kw2.py's form taken out and counted."""

    def __init__(self, path: Path):
        self.norm = Norm()
        self.decls: dict[str, str] = {}
        self.body: list[str] = []
        self.where: list[int] = []
        lines = [rename(l) for l in path.read_text().split("\n")]
        current: str | None = None  # the declaration the top-level lines belong to; None in a method
        for node in parse(lines):
            head = re.match(r"(predicate|function|field|domain|method) ([\w$]+)", node.text)
            if head:
                current = None if head.group(1) == "method" else head.group(1) + " " + head.group(2)
                if current is not None:
                    self.decls[current] = ""
            for i in node.lines():
                if current is None:
                    self.put(lines, i)
                elif lines[i].strip() and not lines[i].strip().startswith("//"):
                    t = self.norm.line(lines[i].strip())
                    if t == "decreases" and current.startswith("function pgw_"):
                        self.norm.count("the empty `decreases` of a `pgw_` function (the emitter writes one for every function)")
                        continue
                    self.decls[current] += t + "\n"
        self.drop_tests()

    def put(self, lines: list[str], i: int) -> None:
        s = lines[i].strip()
        if not s or s.startswith("//"):
            return
        if re.fullmatch(r"var w_\w+: \w+", s):
            self.norm.count("a declaration of a walk's ghost local (compared as a count: the place among the method's locals differs)")
            return
        if re.fullmatch(r"w_[hpc] := null|w_r := false|w_[gn]\d+ := 0", s):
            self.norm.count("a reset of a walk's ghost local (items 2 and 9; kw2.py writes none: `w_r` and the resets of the clause's ghosts)")
            return
        if s == "w_r := true":
            self.norm.count("`w_r := true` (question 1417)")
            return
        if s.startswith("assert (w_p != null) && ((perm("):
            self.norm.count("the link row before a step's `package` (record 0077 item 5, question 1416)")
            return
        if re.fullmatch(r"assert !\(\(.*< \(-2147483648\)\) \|\| \(2147483647 < .*\)\)|invariant !\(\(.*< \(-2147483648\)\) \|\| \(2147483647 < .*\)\)", s) and self.ghost_row(lines, i):
            self.norm.count("a ghost's own overflow row before its assignment or its equality (item 11)")
            return
        t, guards = re.subn(r"^if \(w_r && ", "if (", self.norm.line(s))
        if guards:
            self.norm.count("`w_r && ` in the give-back's guard (question 1417)")
        self.body.append(t)
        self.where.append(i + 1)

    @staticmethod
    def ghost_row(lines: list[str], i: int) -> bool:
        """The row is a ghost's: the next line that is no such row assigns a `w_g`/`w_n` or states `w_g == ...`."""
        for j in range(i + 1, min(i + 4, len(lines))):
            t = lines[j].strip()
            if re.match(r"(?:w_[gn]\d+ :=|invariant w_g\d+ ==)", t):
                return True
            if not (t.startswith("assert !((") or t.startswith("invariant !((")):
                return False
        return False

    def drop_tests(self) -> None:
        """Item 5's test before the `else` package, `if (some w_n != w_g) {`: the line and its closing brace are taken out."""
        out: list[str] = []
        where: list[int] = []
        depth: list[bool] = []
        for t, i in zip(self.body, self.where):
            if re.fullmatch(r"if w_n\d+ != w_g\d+(?: \|\| w_n\d+ != w_g\d+)* \{", " ".join(t.replace("(", " ").replace(")", " ").split())) and out and out[-1].endswith("else {"):
                self.norm.count("`if (some w_n != w_g)` round the `else` package (record 0077 item 5)")
                depth.append(True)
                continue
            if t.endswith("{"):
                depth.append(False)
            elif t == "}" and depth and depth.pop():
                continue
            out.append(t)
            where.append(i)
        self.body, self.where = out, where


def k2_classify(enc: list[str], ref: list[str], after: str, before: str, moved: set[str]) -> str:
    both = enc + ref
    if both and all(t in moved for t in both):
        return "the same wand row at another place of its block: record 0077 item 6 (a walk's rows are the last of their block; kw2.py puts its row behind the token row)"
    if all(t.startswith("assert forperm x : Ref [PW_") for t in both) and both:
        return "record item 6: the wrapper row at the walk's own back edge (kw2.py writes none)"
    wrapper = lambda t: t.startswith("assert forperm x : Ref [PW_")
    end = lambda t: wrapper(t) or (t.startswith("assert") and "--*" in t)
    if both and all(end(t) for t in both):
        if any(t.startswith("assert w_r ==>") for t in enc) or any("] :: false" in t for t in enc):
            return "record item 6: the end rows (`w_r ==> perm(W) == none` and `:: false` backstops) where kw2.py asks `perm(W) == none` and exempts `w_c`'s wand"
        if sorted(enc) == sorted(ref):
            return "the same rows, in another order"
        if set(ref) <= set(enc) and all(wrapper(t) for t in set(enc) - set(ref)):
            return "record item 6: the wrapper row at the walk's own back edge (kw2.py writes none)"
        if not enc and any(t.startswith("assert perm (") and t.endswith("== none") for t in ref) and any(t.startswith("assert w_r ==>") for t in moved):
            return "kw2.py's end rows, before the ordinary rows of the other predicates; the encoder writes them in item 6's form behind all ordinary rows (next difference)"
    return "UNEXPLAINED"


def k2_compare(name: str, enc_path: Path, ref_path: Path, label: str) -> int:
    enc, ref = K2Side(enc_path), K2Side(ref_path)
    out: list[str] = []
    unexplained = 0
    for k in sorted(set(enc.decls) | set(ref.decls)):
        if enc.decls.get(k) != ref.decls.get(k):
            unexplained += 1
            d = list(difflib.unified_diff(ref.decls.get(k, "").split("\n"), enc.decls.get(k, "").split("\n"), label, "encoder", lineterm="", n=0))
            out.append(f"UNEXPLAINED the declaration `{k}` differs: " + " | ".join(x[:200] for x in d[2:8]))
    # no leak row of the walk may be missing, whatever its place: the wrapper rows, the wand rows, and the end row (`perm(W) == none`, under `w_r` in the encoder)
    for what, pattern in (("wrapper rows", r"assert forperm x : Ref \[PW_"), ("wand `forperm` rows", r"assert forperm a : Ref , b : Ref"), ("end rows `perm(W) == none`", r"assert (?:w_r ==> \()?perm \(.*--\*.*== none"), ("`package` lines", r"package "), ("`apply` lines", r"apply ")):
        ne, nr = (sum(1 for t in side.body if re.match(pattern, t)) for side in (enc, ref))
        if ne < nr:
            unexplained += 1
            out.append(f"UNEXPLAINED the encoder has {ne} {what}, {label} has {nr}")
    # what was taken out: the encoder lacks none that the reference has, and each step (`if (v != w_p)`) has its link row
    for what, n in sorted(ref.norm.counts.items()):
        if enc.norm.counts.get(what, 0) < n:
            unexplained += 1
            out.append(f"UNEXPLAINED the encoder has {enc.norm.counts.get(what, 0)} of what {label} has {n} of: {what}")
    steps = sum(1 for t in enc.body if re.match(r"if \(?\s?v_\w+ != w_p\b", t))
    links = enc.norm.counts.get("the link row before a step's `package` (record 0077 item 5, question 1416)", 0)
    if steps == 0 or steps != links:
        unexplained += 1
        out.append(f"UNEXPLAINED {links} link rows for {steps} steps")
    # a wand row that each side holds as often, possibly at another place
    moved = {t for t in enc.body if t.startswith("assert w_r ==>") or (t.startswith("assert forperm a : Ref , b : Ref") and enc.body.count(t) == ref.body.count(t))}
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, enc.body, ref.body, autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        why = k2_classify(enc.body[i1:i2], ref.body[j1:j2], enc.body[i2] if i2 < len(enc.body) else "", enc.body[i1 - 1] if i1 else "", moved)
        unexplained += why.startswith("UNEXPLAINED")
        at = enc.where[i1] if i1 < len(enc.where) else "end"
        rat = ref.where[j1] if j1 < len(ref.where) else "end"
        out.append(f"{why}: encoder line {at} {[x[:120] for x in enc.body[i1:i2][:4]]}{' ...' if i2 - i1 > 4 else ''} / {label} line {rat} {[x[:120] for x in ref.body[j1:j2][:4]]}{' ...' if j2 - j1 > 4 else ''}")
    print(f"== {name} against {label}: {len(out)} difference(s), {unexplained} unexplained")
    names = sorted(set(enc.norm.counts) | set(ref.norm.counts))
    for what in names:
        print(f"   taken out, encoder {enc.norm.counts.get(what, 0)} / {label} {ref.norm.counts.get(what, 0)}: {what}")
    for line in out:
        print("   " + line)
    return unexplained


def make_enc(cerastes: str, src: Path, path: Path) -> bool:
    """The encoder's Viper and map of `src` at `path` through the regeneration hook (no Silicon)."""
    path.parent.mkdir(parents=True, exist_ok=True)
    for f in (path, Path(str(path) + ".map")):
        f.unlink(missing_ok=True)
    p = subprocess.run([cerastes, "verify", str(src), f"--keep-vpr={path}", HOOK], capture_output=True, text=True, timeout=600)
    if not path.exists():
        print(f"== {src.stem}: NO Viper (exit {p.returncode}): {(p.stdout + p.stderr).strip()[:200]}")
        return False
    return True


def main(argv: list[str]) -> int:
    opts = {"--cerastes": None, "--enc": None, "--out": str(W / "build/s14/s2/edg-backend/spike-enc"), "--k2src": str(W / "build/s14/s2/part-f-rows"),
            "--target": str(W / "build/s14/s2/il-analyst-l/target")}
    k2 = "--k2" in argv
    names: list[str] = []
    it = iter(a for a in argv[1:] if a != "--k2")
    for a in it:
        if a in opts:
            opts[a] = next(it)
        else:
            names.append(a)
    if not (opts["--cerastes"] or opts["--enc"]):
        print(__doc__.split("\n")[0], file=sys.stderr)
        return 2
    enc_dir = Path(opts["--enc"] or opts["--out"])
    total = 0
    if k2:
        names = names or ["b1_count", "b2_push_all"]
        for name in names:
            path = enc_dir / f"{name}.vpr"
            if opts["--cerastes"] and not make_enc(opts["--cerastes"], Path(opts["--k2src"]) / f"{name}.c", path):
                total += 1
                continue
            total += k2_compare(name, path, PLAN / f"vpr/{name}.kw.vpr", "kw2")
            total += k2_compare(name, path, Path(opts["--target"]) / f"{name}.kw.vpr", "T-O target")
        print(f"{len(names)} program(s), {total} unexplained")
        return 1 if total else 0
    names = names or sorted(p.name[: -len(".kw.vpr")] for p in (PLAN / "vpr").glob("*.kw.vpr") if not p.name.startswith("b"))
    for name in names:
        path = enc_dir / f"{name}.vpr"
        if opts["--cerastes"] and not make_enc(opts["--cerastes"], PLAN / f"programs/{name}.c", path):
            total += 1
            continue
        total += compare(name, path)
    print(f"{len(names)} program(s), {total} unexplained")
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
