#!/usr/bin/env python3
"""unleast_test.py [<base vpr tree>]: unleast.py's test.  Part 1: hand-written texts (round trips and refusals).  Part 2,
with a tree (default S/base/vpr, skipped with a note if absent): the forward transform built here from each emitted method
with a first-slot row (the statement from the marked row's trigger, bounds and receiver, as the lowering will write it)
and the inverse must give the file back byte for byte; a first slot the inverse's rule does not reproduce is listed."""

from __future__ import annotations

import re
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import invcommon  # noqa: E402
import unleast  # noqa: E402
from invcommon import Refused  # noqa: E402

S = Path(__file__).resolve().parent.parent
TREE = S / "base" / "vpr"

SLOT = "loc(block_of(t__1), offset_of(t__1))"
RNG = "((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2)))"


def statement(n, recv, field, rng, count, binders=("k",), ind="  "):
    w = {binders[0]: f"lw__{n}", **{b: f"lw{b}__{n}" for b in binders[1:]}}
    head = ", ".join(f"{b}: Int" for b in binders)
    rw = unleast.substitute(rng, w)
    xw = unleast.substitute(recv, w)
    out = [f"{ind}var lm__{n}: Perm", f"{ind}var lw__{n}: Int"] + [f"{ind}var lw{b}__{n}: Int" for b in binders[1:]]
    out.append(f"{ind}inhale ({count} > 0) ==> ((forall {head} :: {{ {recv} }} {rng} ==> (lm__{n} <= perm({recv}.{field})))"
               f" && ({rw} && (lm__{n} == perm({xw}.{field})))) {unleast.TAG}")
    return out


BASE = [
    "// a test", "method f() ", "{",
    f"  assert !((t__2 > 0) && ((perm({SLOT}.v_int) == none) || (perm({SLOT}.d_int) == none)))",
    f"  t__5 := ((t__2 > 0) ? ((perm({SLOT}.v_int) < perm({SLOT}.d_int)) ? perm({SLOT}.v_int) : perm({SLOT}.d_int)) : none) / 2",
    "  assert none < t__5", "}", "",
]


def forward_base() -> list[str]:
    out = BASE[:4]
    recv = "loc(block_of(t__1), k)"
    out += statement(0, recv, "v_int", RNG, "t__2") + statement(1, recv, "d_int", RNG, "t__2")
    bind = BASE[4].replace(f"perm({SLOT}.v_int)", "lm__0").replace(f"perm({SLOT}.d_int)", "lm__1")
    return out + [bind] + BASE[5:]


class Fixtures(unittest.TestCase):
    def assert_inverts(self, new, base):
        out, origin = unleast.inverse(new)
        self.assertEqual("\n".join(out), "\n".join(base))
        self.assertEqual(len(origin), len(base))

    def test_round_trip(self):
        self.assert_inverts(forward_base(), BASE)

    def test_offset_and_inner_binders(self):
        recv = "loc(member(loc(block_of(t__1), k), 0), j)"
        rng = "(((offset_of(t__1) + 2) <= k) && (k < ((offset_of(t__1) + 2) + t__2))) && ((0 <= j) && (j < 3))"
        rng = f"({rng})"
        first = "loc(member(loc(block_of(t__1), offset_of(t__1) + 2), 0), 0)"
        base = ["{", f"  t__5 := perm({first}.v_int) / 2", "}"]
        new = ["{"] + statement(0, recv, "v_int", rng, "t__2", ("k", "j")) + [f"  t__5 := lm__0 / 2", "}"]
        self.assert_inverts(new, base)

    def test_copy(self):
        recv = "loc(block_of(t__3), k)"
        rng = "((0 <= k) && (k < 4))"
        base = ["{", "  t__4 := (perm(t__3.v_int) < perm(t__3.d_int)) ? perm(t__3.v_int) : perm(t__3.d_int)", "}"]
        new = ["{"] + statement(0, recv, "v_int", rng, "4") + statement(1, recv, "d_int", rng, "4") + [
            "  t__4 := (lm__0 < lm__1) ? lm__0 : lm__1", "}"]
        self.assert_inverts(new, base)

    def test_map_and_header(self):
        new = forward_base()
        out, origin = unleast.inverse(new)
        mp = ["4\tassert.failed\tx", f"{len(new) - 3}\tassert.failed\ty", ""]
        got = invcommon.restore_map(mp, origin)
        self.assertEqual(got, ["4\tassert.failed\tx", f"{len(BASE) - 3}\tassert.failed\ty", ""])
        head = ["// doc", f"// expect: error permission @ L{len(new) - 1}"] + new
        o2, origin2 = unleast.inverse(head)
        self.assertEqual(invcommon.restore_header(o2, origin2)[1], f"// expect: error permission @ L{len(BASE) - 1}")

    def test_map_on_removed_line(self):
        out, origin = unleast.inverse(forward_base())
        with self.assertRaises(Refused):
            invcommon.restore_map(["5\tx\ty"], origin)

    def test_unordered_map(self):
        out, origin = unleast.inverse(forward_base())
        with self.assertRaises(Refused):
            invcommon.restore_map(["9\tx\ty", "4\tx\ty"], origin)

    def refused(self, new):
        with self.assertRaises(Refused):
            unleast.inverse(new)

    def test_refusals(self):
        good = forward_base()
        k = next(i for i, x in enumerate(good) if "inhale" in x)
        bound = good[k]

        def with_line(text):
            return good[:k] + [text] + good[k + 1:]

        for text in ("  inhale false // cerastes:inhale-ok x",
                     "  assume false",
                     bound.replace("(t__2 > 0)", "(t__2 >= 0)"),
                     bound.replace("(lm__0 <= ", "(lm__0 < "),
                     bound.replace("(lm__0 == ", "(lm__0 <= "),
                     bound.replace("lw__0 < (offset_of(t__1) + t__2)", "lw__0 < (offset_of(t__1) + t__4)"),
                     bound.replace("{ loc(block_of(t__1), k) }", "{ loc(block_of(t__3), k) }"),
                     bound.replace("record 0081", "record 0082"),
                     bound.replace("perm(loc(block_of(t__1), lw__0).v_int)", "perm(loc(block_of(t__1), lw__0).d_int)")):
            with self.subTest(text=text[:60]):
                self.assertNotEqual(text, bound)
                self.refused(with_line(text))
        self.refused(good[:k] + good[k + 1:])  # no inhale
        self.refused(good[:k - 1] + good[k:])  # no witness var
        self.refused(good[:-4] + ["  assert true"] + good[-4:])  # harmless here; a line between: below
        b = next(i for i, x in enumerate(good) if x.startswith("  t__5 := "))
        self.refused(good[:b] + ["  assert true"] + good[b:])  # a line between statement and binding
        self.refused(good[:b] + [good[b].replace("lm__1", "none")] + good[b + 1:])  # an lm not used
        self.refused(good[:b + 1] + ["  t__9 := lm__0"] + good[b + 1:])  # an lm named twice
        self.refused(good[:b + 1] + ["  assert lm__0 == none"] + good[b + 1:])
        self.refused(good[:b])  # no binding
        self.refused(good[:b] + ["  assume true"] + good[b:])
        self.refused(good[:3] + ["  inhale acc(x.v_int)"] + good[3:])
        dup = good[:b] + statement(0, "loc(block_of(t__1), k)", "v_int", RNG, "t__2") + good[b:]
        self.refused(dup)  # a number declared twice
        rng = f"({RNG[1:-1]} && ((1 <= j) && (j < 3)))"
        recv = "loc(member(loc(block_of(t__1), k), 0), j)"
        self.refused(["{"] + statement(0, recv, "v_int", rng, "t__2", ("k", "j")) + ["  t__5 := lm__0", "}"])


FIRST_ROW = re.compile(r"!\(\((?P<c>\w+) > 0\) && \(\(perm\((?P<f>.*?)\.v_(?P<t>\w+)\) == none\) \|\| "
                       r"\(perm\((?P=f)\.d_(?P=t)\) == none\)\)\)\)*$")
MARKED = re.compile(r"^ *assert (?:\(.*?\) ==> \()?forall (k: Int(?:, j: Int(?:, l: Int)?)?) :: \{ (.*?) \} (\(.*) ==> acc\((.*?)"
                    r"\.([vd]_\w+), .*\)\)?$")
BIND = re.compile(r"^( *)(\w+) := (.*)$")


def forward(lines):
    """The least statements written into an emitted method's text, as the lowering will; (new lines, statements written,
    first slots the rule does not reproduce)."""
    out, written, odd = [], 0, []
    start = 0
    n_method = 0
    i = 0
    pend: list[tuple[str, str, str]] = []  # (F, type suffix, count) of first-slot rows seen since the last binding
    while i < len(lines):
        line = lines[i]
        if line.startswith("method ") or line == "}":
            pend, n_method = [], 0
        r = FIRST_ROW.search(line)
        if r:
            pend.append((r["f"], r["t"], r["c"]))
        b = BIND.match(line)
        if b and pend:
            ind, name, rhs = b.groups()
            todo = [(f, t, c) for f, t, c in pend if f"perm({f}.v_{t})" in rhs or f"perm({f}.d_{t})" in rhs]
            if todo:
                stmts = []
                for f, t, c in todo:
                    for field in (f"v_{t}", f"d_{t}"):
                        if f"perm({f}.{field})" not in rhs:
                            continue
                        found = marked_for(lines, i, f, field, c)
                        if found is None:
                            odd.append(f"{f}.{field}")
                            continue
                        binders, recv, rng = found
                        lows = unleast.bounds(rng, binders)
                        try:
                            first = unleast.first_slot(recv, binders, lows)
                        except Refused:
                            odd.append(f"{f}.{field}")
                            continue
                        if first != f:
                            odd.append(f"{f} is not {first}")
                            continue
                        stmts += statement(n_method, recv, field, rng, c, tuple(binders), ind)
                        rhs = rhs.replace(f"perm({f}.{field})", f"lm__{n_method}")
                        n_method += 1
                        written += 1
                out += stmts
                line = f"{ind}{name} := {rhs}"
                pend = [x for x in pend if x not in todo]
        out.append(line)
        i += 1
    return out, written, odd


def marked_for(lines, at, f, field, count):
    for x in lines[at + 1:]:
        if x == "}":
            return None
        m = MARKED.match(x)
        if not m or m[5] != field:
            continue
        binders = [p.split(":")[0] for p in m[1].split(", ")]
        recv, rng = m[2], m[3]
        if not rng.startswith("(") or f" + {count}))" not in rng:
            continue
        try:
            lows = unleast.bounds(rng, binders)
            if unleast.first_slot(recv, binders, lows) != f:
                continue
        except Refused:
            continue
        return binders, recv, rng
    return None


class Emitted(unittest.TestCase):
    def test_base_tree(self):
        if not TREE.is_dir():
            self.skipTest(f"no tree {TREE}")
        files = written = 0
        odd: dict[str, list[str]] = {}
        refused: dict[str, str] = {}
        for p in sorted(TREE.rglob("*.vpr")):
            text = p.read_text()
            if ") == none) || (perm(" not in text:
                continue
            lines = text.split("\n")
            new, w, o = forward(lines)
            rel = p.relative_to(TREE).as_posix()
            if o:
                odd[rel] = o
            if not w:
                continue
            files += 1
            written += w
            try:
                back, _ = unleast.inverse(new)
            except Refused as e:
                refused[rel] = str(e)
                continue
            self.assertEqual("\n".join(back), text, rel)
        print(f"\nemitted tree: {files} files got {written} statements and inverted; refused {len(refused)}; "
              f"files with a first slot the forward could not pair {len(odd)}")
        for k, v in list(refused.items())[:5] + list(odd.items())[:5]:
            print("  ", k, str(v)[:300])
        self.assertEqual(refused, {})


class TreeMode(unittest.TestCase):
    """compare_trees over a small pair made from S/base's files: the base's copies, and the forward transform with the map
    and the header's lines renumbered as the lowering would."""

    def test_pair(self):
        import shutil
        import tempfile
        if not TREE.is_dir():
            self.skipTest(f"no tree {TREE}")
        with tempfile.TemporaryDirectory(dir=S) as d:
            new_dir, base_dir = Path(d) / "new", Path(d) / "base"
            new_dir.mkdir()
            base_dir.mkdir()
            n = 0
            for p in sorted(TREE.rglob("*.vpr")):
                text = p.read_text()
                if ") == none) || (perm(" not in text:
                    continue
                new, w, _ = forward(text.split("\n"))
                if not w:
                    continue
                _, origin = unleast.inverse(new)
                new_of = dict(enumerate(origin, 1))  # base line -> new line
                new = [re.sub(r"^(// expect: error \S+ @ L)(\d+)$", lambda m: f"{m[1]}{new_of[int(m[2])]}", x) for x in new]
                rows = Path(str(p) + ".map").read_text().split("\n")
                mp = [f"{new_of[int(r.partition(chr(9))[0])]}\t{r.partition(chr(9))[2]}" if r else r for r in rows]
                name = f"f{n}.vpr"
                (base_dir / name).write_text(text)
                shutil.copy(str(p) + ".map", base_dir / (name + ".map"))
                (new_dir / name).write_text("\n".join(new))
                (new_dir / (name + ".map")).write_text("\n".join(mp))
                n += 1
                if n >= 40:
                    break
            self.assertTrue(n, "no file with a first-slot lend")
            self.assertEqual(invcommon.compare_trees(unleast.inverse, new_dir, base_dir, None), 0)
            victim = base_dir / "f0.vpr"
            victim.write_text(victim.read_text().replace("assert", "assume", 1))
            self.assertEqual(invcommon.compare_trees(unleast.inverse, new_dir, base_dir, None), 1)


if __name__ == "__main__":
    if len(sys.argv) > 1 and not sys.argv[1].startswith("-"):
        TREE = Path(sys.argv.pop(1))
    unittest.main()
