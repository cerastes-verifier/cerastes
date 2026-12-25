#!/usr/bin/env python3
"""cmpspike.py (--cerastes BIN | --enc DIR) [--out DIR] [name ...]: the encoder's Viper of a planning program against the planning's `vpr/<name>.kw.vpr` (tools/kw.py), ghost names apart; every
difference with the point of spikes.md's "Where the tools' Viper differs from the plan's section 2" that explains it, or as UNEXPLAINED.  --cerastes makes the encoder's files (the regeneration hook,
no Silicon) under --out (default build/s14/s1/edg-backend/spike-enc); --enc reads DIR/<name>.vpr.  Without names: every planning program with a kw file but the K2 ones (b*: Part F).  Exits 1 on an
unexplained difference.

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
    return re.sub(r"\bw_([hpc])(?:_\d+|[A-Z])?\b", r"w_\1", s)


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
        for node in parse(self.lines):
            self.put(node)

    def flat(self, nodes: list[Node]) -> list[str]:
        return [self.lines[i].strip() for n in nodes for i in n.lines()]

    def add(self, text: str, idx: int) -> None:
        self.items.append((text, idx))

    def put(self, node: Node) -> None:
        s = node.text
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
    counts = f"give-backs {len(enc.bodies)}/{len(kw.bodies)}, resets {enc.resets}/{kw.resets} (points 2, 10), rows before the step {enc.steprows}/{kw.steprows} (point 8), link rows {enc.links} for {enc.steps} step(s), ghost decls {enc.decls}/{kw.decls} (encoder/kw)"
    print(f"== {name}: {len(out)} difference(s), {unexplained} unexplained; {counts}")
    for line in out:
        print("   " + line)
    return unexplained


def main(argv: list[str]) -> int:
    opts = {"--cerastes": None, "--enc": None, "--out": str(W / "build/s14/s1/edg-backend/spike-enc")}
    names: list[str] = []
    it = iter(argv[1:])
    for a in it:
        if a in opts:
            opts[a] = next(it)
        else:
            names.append(a)
    if not (opts["--cerastes"] or opts["--enc"]):
        print(__doc__.split("\n")[0], file=sys.stderr)
        return 2
    names = names or sorted(p.name[: -len(".kw.vpr")] for p in (PLAN / "vpr").glob("*.kw.vpr") if not p.name.startswith("b"))
    enc_dir = Path(opts["--enc"] or opts["--out"])
    total = 0
    for name in names:
        path = enc_dir / f"{name}.vpr"
        if opts["--cerastes"]:
            enc_dir.mkdir(parents=True, exist_ok=True)
            for f in (path, Path(str(path) + ".map")):
                f.unlink(missing_ok=True)
            p = subprocess.run([opts["--cerastes"], "verify", str(PLAN / f"programs/{name}.c"), f"--keep-vpr={path}", HOOK], capture_output=True, text=True, timeout=600)
            if not path.exists():
                print(f"== {name}: NO Viper (exit {p.returncode}): {(p.stdout + p.stderr).strip()[:200]}")
                total += 1
                continue
        total += compare(name, path)
    print(f"{len(names)} program(s), {total} unexplained")
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
