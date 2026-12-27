#!/usr/bin/env python3
"""unorderd_test.py [<base vpr tree>]: unorderd.py's test.  Part 1: the planning's order-D files (internal/pending/m4.5e1f/
planning/orderd, inverted against the base their .origin names) and hand-written texts (guarded atoms, a return's rows,
refusals).  Part 2, with a tree (default S/base/vpr, skipped with a note if absent): order D written here into the emitted
calls (each owned atom's marked rows moved before its shape row) and inverted back byte for byte."""

from __future__ import annotations

import re
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import invcommon  # noqa: E402
import unorderd  # noqa: E402
from invcommon import Refused  # noqa: E402

S = Path(__file__).resolve().parent.parent
PLANNING = Path(invcommon.W) / "internal/pending/m4.5e1f/planning/orderd"
TREE = S / "base" / "vpr"

R = "loc(block_of(t__0), k)"
RNG = "((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1)))"
Q = f"forall k: Int :: {{ {R} }} {RNG} ==> "
V, D = f"  assert {Q}acc({R}.v_int)", f"  assert {Q}acc({R}.d_int)"
SHAPE = "  assert ((t__0 != null) && (0 <= t__1)) && ((offset_of(t__0) + t__1) <= len(block_of(t__0)))"
LIVE = "  assert perm(lvloc(block_of(t__0)).lv) > none"
AMOUNT = ["  t__2 := perm(lvloc(block_of(t__0)).lv) / 2", "  assert none < t__2", "  assert t__2 < write"]
FLAGS = f"  assert {Q}{R}.d_int"
RANGE_ROW = f"  assert {Q}({R}.d_int ==> (((-1) <= {R}.v_int)))"
CALL = "  f_g__0(t__0, t__1, t__2)"


def call(body_before_call):
    return ["method m()", "{"] + body_before_call + [CALL, "}", ""]


BASE = call([SHAPE, LIVE] + AMOUNT + [V, D, FLAGS, RANGE_ROW])
NEW = call([V, D, SHAPE, LIVE] + AMOUNT + [FLAGS, RANGE_ROW])


def guarded(lines):
    return [f"  if (v_g) {{", "  " + lines[0], "  " + lines[1], "  }"]


GSHAPE = f"  assert (v_g) ==> ({SHAPE.strip()[len('assert '):]})"
GFLAGS = f"  assert (v_g) ==> ({FLAGS.strip()[len('assert '):]})"
GBASE = call([GSHAPE, LIVE] + AMOUNT + guarded([V, D]) + [GFLAGS])
GNEW = call(guarded([V, D]) + [GSHAPE, LIVE] + AMOUNT + [GFLAGS])
# a return: the marked rows come before the shape row in the base too, and no amounts follow
RETURN = ["method r()", "{", V, D, SHAPE, FLAGS, "  label l_end", "}", ""]


class Fixtures(unittest.TestCase):
    def assert_inverts(self, new, base):
        out, origin = unorderd.inverse(new)
        self.assertEqual("\n".join(out), "\n".join(base))
        self.assertEqual(sorted(o for o in origin if o), list(range(1, len(new) + 1)))

    def test_unguarded(self):
        self.assert_inverts(NEW, BASE)

    def test_guarded(self):
        self.assert_inverts(GNEW, GBASE)

    def test_return_untouched(self):
        out, origin = unorderd.inverse(RETURN)
        self.assertEqual(out, RETURN)

    def test_base_untouched(self):
        out, origin = unorderd.inverse(BASE)
        self.assertEqual(out, BASE)

    def test_map(self):
        out, origin = unorderd.inverse(NEW)
        # NEW lines: 3 V, 4 D, 5 SHAPE, ...: the base has SHAPE at 3 and V at 8
        mp = ["3\ta\tv", "4\ta\td", "5\ta\tshape", ""]
        self.assertEqual(invcommon.restore_map(mp, origin), ["3\ta\tshape", "8\ta\tv", "9\ta\td", ""])

    def test_refusals(self):
        with self.assertRaises(Refused):
            unorderd.inverse(call([V, SHAPE, LIVE] + AMOUNT + [FLAGS]))  # an odd row
        with self.assertRaises(Refused):
            unorderd.inverse(call([D, V, SHAPE, LIVE] + AMOUNT + [FLAGS]))  # flag before value
        with self.assertRaises(Refused):
            unorderd.inverse(call([V, D.replace("d_int", "d_long"), SHAPE, LIVE] + AMOUNT + [FLAGS]))


class NoTrailingRow(unittest.TestCase):
    """A marked parameter's atom of a type with no range has no flag or range row: the pair goes where the rows end."""

    def test_one_atom(self):
        sums = "  assert perm(lvloc(block_of(t__0)).lv) >= t__2"
        base = call([SHAPE, LIVE] + AMOUNT + [V, D, sums])
        new = call([V, D, SHAPE, LIVE] + AMOUNT + [sums])
        out, _ = unorderd.inverse(new)
        self.assertEqual(out, base)

    def test_before_a_later_atom(self):
        other = [x.replace("t__0", "t__3").replace("t__1", "t__4") for x in (SHAPE, V, D, FLAGS)]
        shape3, v3, d3, flags3 = other
        base = call([SHAPE, LIVE, shape3, LIVE] + AMOUNT + [V, D, v3, d3, flags3])
        new = call([V, D, SHAPE, LIVE, v3, d3, shape3, LIVE] + AMOUNT + [flags3])
        out, _ = unorderd.inverse(new)
        self.assertEqual(out, base)


class Planning(unittest.TestCase):
    def test_planning_files(self):
        files = sorted(PLANNING.glob("*.d.vpr"))
        self.assertTrue(files, "the planning's order-D files are missing")
        for f in files:
            new = f.read_text().split("\n")
            o = [int(x) for x in Path(str(f) + ".origin").read_text().split("\n")]
            base = [""] * len(new)
            for line, n in zip(new, o):
                base[n - 1] = line
            with self.subTest(f.name):
                out, _ = unorderd.inverse(new)
                self.assertEqual("\n".join(out), "\n".join(base))


def forward(lines):
    """Order D written into the calls of an emitted method: each owned atom's marked rows (bare or in `if` blocks) after the
    amounts of a call move before the shape row of its block in the same call."""
    moves = {}
    taken: set[int] = set()
    i = 0
    while i < len(lines):
        s = lines[i]
        m = re.match(r"^( *)assert (\(.*\) ==> \()?\(*(\w+) != null\)", s)
        if m and not s.startswith(m[1] + "assert forall ") and f"len(block_of({m[3]}))" in s and unorderd.in_a_call(lines, i, m[1]):
            indent, block = m[1], m[3]
            guard = None
            g = re.match(rf"^{indent}assert \((.*)\) ==> \(", s)
            if g and s.startswith(f"{indent}assert ({g[1]}) ==> ("):
                guard = s[len(indent) + 7:]
                guard = guard[1: unorderd.group(guard, 0) - 1]
            j = i + 1
            amounts = False
            while j < len(lines):
                t = lines[j]
                if t == "}" or re.match(rf"^{indent}(?:[\w, ]+ := )?(?:f_|fnptr_call_)\w+\(", t):
                    break
                amounts = amounts or bool(re.match(rf"^{indent}assert t__\d+ < write$", t))
                b = unorderd.marked_block(lines, j)
                if amounts and b and b[2][0][1][5] == block and (b[1][1] if b[1] else None) == guard:
                    moves.setdefault(i, []).extend(range(j, b[0]))
                    taken.update(range(j, b[0]))
                    j = b[0]
                    continue
                j += 1
        i += 1
    out = []
    for n, line in enumerate(lines):
        out += [lines[k] for k in moves.get(n, [])]
        if n not in taken:
            out.append(line)
    return out, len(moves)


class Emitted(unittest.TestCase):
    def test_base_tree(self):
        if not TREE.is_dir():
            self.skipTest(f"no tree {TREE}")
        files = atoms = guardedn = 0
        refused: dict[str, str] = {}
        wrong: dict[str, int] = {}
        for p in sorted(TREE.rglob("*.vpr")):
            lines = p.read_text().split("\n")
            new, n = forward(lines)
            if not n:
                continue
            files += 1
            atoms += n
            guardedn += any(x.startswith(("  if (", "    if (")) for x in new)
            rel = p.relative_to(TREE).as_posix()
            try:
                back, _ = unorderd.inverse(new)
            except Refused as e:
                refused[rel] = str(e)
                continue
            if back != lines:
                wrong[rel] = next((i + 1 for i, (x, y) in enumerate(zip(back, lines)) if x != y), -1)
        print(f"\nemitted tree: order D written into {files} files ({atoms} atoms) and inverted; refused {len(refused)}, "
              f"different {len(wrong)}")
        for k, v in list(refused.items())[:5] + list(wrong.items())[:5]:
            print("  ", k, str(v)[:300])
        self.assertEqual((refused, wrong), ({}, {}))


if __name__ == "__main__":
    if len(sys.argv) > 1 and not sys.argv[1].startswith("-"):
        TREE = Path(sys.argv.pop(1))
    unittest.main()
