#!/usr/bin/env python3
"""unland.py accepts the landing move and refuses every other change.  usage: test_unland.py"""
import pathlib
import subprocess
import sys
import tempfile
import unittest

TOOL = pathlib.Path(__file__).resolve().parent / "unland.py"

# a self-test case: a function with a result (two returns in loops, one of them at depth 2, one outside) and a `void` one
BASE = """\
// a case
// expect: error assert:assertion.false @ L{A}
// expect: error postcondition:assertion.false @ L{P}
// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit

method f(p: Ref) returns (res: Int)
  requires acc(p.v_int)
{
  while (true)
    invariant true
  {
    while (true)
      invariant true
    {
      if (p.v_int == 0) {
        res := 1
        assert p.v_int == 0
        if (res == 1) {
          exhale acc(p.v_int)
        }
        goto l_end
      }
    }
  }
  while (true)
  {
    res := 2
    assert res == 3
    goto l_end
  }
  res := 4
  assert res == 4
  goto l_end
  assert false
  label l_end
  assert forperm t: Ref [t.tok] :: false
}

method g()
{
  while (true)
  {
    assert true
    goto l_end
  }
  label l_end
}
"""

NEW = """\
// a case
// expect: error assert:assertion.false @ L{A}
// expect: error postcondition:assertion.false @ L{P}
// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit

method f(p: Ref) returns (res: Int)
  requires acc(p.v_int)
{
  while (true)
    invariant true
  {
    while (true)
      invariant true
    {
      if (p.v_int == 0) {
        res := 1
        goto l_ret__1
      }
    }
  }
  while (true)
  {
    res := 2
    goto l_ret__2
  }
  res := 4
  assert res == 4
  goto l_end
  assert false
  goto l_end
  label l_ret__1
  assert p.v_int == 0
  if (res == 1) {
    exhale acc(p.v_int)
  }
  goto l_end
  label l_ret__2
  assert res == 3
  goto l_end
  label l_end
  assert forperm t: Ref [t.tok] :: false
}

method g()
{
  while (true)
  {
    goto l_ret__1
  }
  goto l_end
  label l_ret__1
  assert true
  goto l_end
  label l_end
}
"""


def at_lines(text):
    """`text` with its `@ L{A}` and `@ L{P}` header lines filled in."""
    lines = text.split("\n")
    return text.replace("{A}", str(lines.index(next(x for x in lines if x.strip() == "assert p.v_int == 0")) + 1)) \
        .replace("{P}", str(lines.index(next(x for x in lines if x.strip() == "assert res == 3")) + 1))


def program(text):
    """A program's file: without a self-test case's header."""
    return text[text.index("// cerastes:"):]


SELF_BASE, SELF_NEW = at_lines(BASE), at_lines(NEW)
BASE, NEW = program(SELF_BASE), program(SELF_NEW)
A, P = (SELF_NEW.split("\n")[n].rsplit("L", 1)[1] for n in (1, 2))


def numbered(text, entries):
    """A map: one entry per (line text, category, C line), at that line of `text` (the text's `n`th occurrence)."""
    lines = text.split("\n")
    seen = {}
    out = []
    for row, cat, c_line in entries:
        at = [n for n, line in enumerate(lines, 1) if line.strip() == row][seen.get(row, 0)]
        seen[row] = seen.get(row, 0) + 1
        out.append((at, "%d\tassert.failed\t%s\tt.c\t%d\t3\tmessage %s" % (at, cat, c_line, row)))
    return "".join(e + "\n" for _, e in sorted(out, key=lambda e: e[0]))


# the rows of one return have one C line
ENTRIES = [("assert p.v_int == 0", "assert", 10), ("exhale acc(p.v_int)", "permission", 10), ("assert res == 3", "postcondition", 20),
           ("assert res == 4", "postcondition", 30), ("assert false", "missing-return", 40),
           ("assert forperm t: Ref [t.tok] :: false", "leak", 41), ("assert true", "assert", 50)]
BASE_MAP, NEW_MAP = numbered(BASE, ENTRIES), numbered(NEW, ENTRIES)
SELF_BASE_MAP, SELF_NEW_MAP = numbered(SELF_BASE, ENTRIES), numbered(SELF_NEW, ENTRIES)


class Unland(unittest.TestCase):
    def run_tool(self, new=NEW, new_map=NEW_MAP, base=BASE, base_map=BASE_MAP, new_extra=None):
        with tempfile.TemporaryDirectory() as d:
            for side, text, map_text, extra in (("base", base, base_map, None), ("new", new, new_map, new_extra)):
                root = pathlib.Path(d, side)
                root.mkdir()
                files = {"a.vpr": text, "a.vpr.map": map_text, "same.vpr": "method h()\n{\n}\n", "same.vpr.map": "",
                         "MANIFEST": "run %s\na.vpr\nsame.vpr\n" % side}
                files.update(extra or {})
                for name, t in files.items():
                    if t is not None:
                        (root / name).write_text(t)
            listing = pathlib.Path(d, "list")
            listing.write_text("a.vpr\n")
            r = subprocess.run([sys.executable, str(TOOL), str(pathlib.Path(d, "base")), str(pathlib.Path(d, "new")),
                                "--list", str(listing)], capture_output=True, text=True)
            return r.returncode, r.stdout + r.stderr

    def refused(self, why, **kwargs):
        code, out = self.run_tool(**kwargs)
        self.assertEqual(code, 1, out)
        self.assertIn(why, out)

    def edit(self, old, new, count=1, text=NEW):
        self.assertEqual(text.count(old), count, old)
        return text.replace(old, new, 1)

    def test_accepts_the_move(self):
        code, out = self.run_tool()
        self.assertEqual(code, 0, out)
        self.assertIn("proved by inversion (each with its .map) 1; refused 0; statements listed before a jump 0; listed and not proved 0", out)

    def refused_case(self, why, old, new):
        """A self-test case with the line(s) `old` replaced by `new`."""
        self.refused(why, new=self.edit(old, new, text=SELF_NEW), new_map=SELF_NEW_MAP, base=SELF_BASE, base_map=SELF_BASE_MAP)

    def test_accepts_the_move_of_a_self_test_case(self):
        code, out = self.run_tool(new=SELF_NEW, new_map=SELF_NEW_MAP, base=SELF_BASE, base_map=SELF_BASE_MAP)
        self.assertEqual(code, 0, out)

    def test_accepts_identical_trees_but_names_the_unmoved_listed_file(self):
        self.refused("LISTED, NOT PROVED AS MOVED a.vpr", new=BASE, new_map=BASE_MAP)

    def test_landing_nobody_jumps_to(self):
        self.refused("jumps are", new=self.edit("  label l_end\n  assert forperm",
                                                "  label l_ret__3\n  assert true\n  goto l_end\n  label l_end\n  assert forperm"))

    def test_two_jumps_to_one_landing(self):
        self.refused("jumps are", new=self.edit("goto l_ret__2", "goto l_ret__1"))

    def test_jumps_swapped(self):
        text = self.edit("    res := 2\n    goto l_ret__2", "    res := 2\n    goto l_ret__1")
        text = text.replace("        goto l_ret__1", "        goto l_ret__2", 1)
        self.refused("jumps are", new=text)

    def test_labels_out_of_order(self):
        text = self.edit("  label l_ret__2\n", "  label l_ret__9\n")
        self.refused("not 1 to n in order", new=text)

    def test_row_outside_a_landing(self):
        self.refused("does not end in `goto l_end`",
                     new=self.edit("  goto l_end\n  label l_ret__2\n", "  goto l_end\n  assert true\n  label l_ret__2\n"))
        self.refused("no `goto l_end` before the first landing",
                     new=self.edit("  assert false\n  goto l_end\n", "  assert false\n  goto l_end\n  assert true\n"))

    def test_dropped_row(self):
        self.refused("not the base text", new=self.edit("  assert res == 3\n", ""))

    def test_reordered_rows(self):
        self.refused("not the base text", new=self.edit("  assert p.v_int == 0\n  if (res == 1) {\n    exhale acc(p.v_int)\n  }\n",
                                                        "  if (res == 1) {\n    exhale acc(p.v_int)\n  }\n  assert p.v_int == 0\n"))

    def test_row_moved_to_another_landing(self):
        self.refused("not the base text", new=self.edit("  assert res == 3\n", "  assert res == 3\n  assert p.v_int == 0\n"))

    def test_fall_through_row_dropped(self):
        self.refused("not the base text", new=self.edit("  assert false\n  goto l_end\n  label l_ret__1", "  goto l_end\n  label l_ret__1"))

    def test_row_left_in_the_loop(self):
        text = self.edit("        res := 1\n        goto l_ret__1", "        res := 1\n        assert p.v_int == 0\n        goto l_ret__1")
        self.refused("is not the result's assignment", new=text.replace("  label l_ret__1\n  assert p.v_int == 0\n", "  label l_ret__1\n"))

    def test_landing_with_two_c_positions(self):
        rows = [ENTRIES[0], ("exhale acc(p.v_int)", "permission", 11), *ENTRIES[2:]]
        self.refused("rows of 2 C positions", new_map=numbered(NEW, rows), base_map=numbered(BASE, rows))

    def test_call_that_assigns_a_temporary(self):
        self.refused("not a statement of a return's rows", new=self.edit("  assert res == 3\n", "  t__0 := g()\n  assert res == 3\n"))

    def late(self, c_line):
        """`g`'s first row left before the jump, its second in the landing."""
        base = self.edit("    assert true\n    goto l_end\n", "    assert 1 == 1\n    assert 2 == 2\n    goto l_end\n", text=BASE)
        text = self.edit("    goto l_ret__1\n  }\n  goto l_end\n  label l_ret__1\n  assert true\n",
                         "    assert 1 == 1\n    goto l_ret__1\n  }\n  goto l_end\n  label l_ret__1\n  assert 2 == 2\n")
        rows = [*ENTRIES[:-1], ("assert 1 == 1", "assert", c_line), ("assert 2 == 2", "assert", 50)]
        code, out = self.run_tool(new=text, new_map=numbered(text, rows), base=base, base_map=numbered(base, rows))
        self.assertEqual(code, 0, out)
        return out

    def test_a_row_at_the_returns_position_before_the_jump_is_listed(self):
        out = self.late(50)
        self.assertIn("LISTED, AT THE RETURN'S POSITION BEFORE ITS JUMP a.vpr: line ", out)
        self.assertIn(": assert 1 == 1", out)
        self.assertIn("statements listed before a jump 0", self.late(49))

    def test_a_move_that_reorders_the_header(self):
        def case(text, first, second):
            lines = text.split("\n")
            head = "".join("// expect: error %s:assertion.false @ L%d\n" % (cat, lines.index(row) + 1 + 3)
                           for cat, row in (first, second))
            return "// a case\n" + head + text

        loop, after = ("assert", "  assert p.v_int == 0"), ("postcondition", "  assert res == 4")
        base = case(BASE, ("assert", "        assert p.v_int == 0"), after)
        new = case(NEW, after, loop)
        maps = [numbered(t, ENTRIES) for t in (base, new)]
        code, out = self.run_tool(new=new, new_map=maps[1], base=base, base_map=maps[0])
        self.assertEqual(code, 0, out)
        self.refused("generator's order", new=case(NEW, loop, after), new_map=maps[1], base=base, base_map=maps[0])

    def test_result_assignment_moved(self):
        text = self.edit("    res := 2\n    goto l_ret__2", "    goto l_ret__2")
        self.refused("is not the result's assignment", new=text)
        self.refused("not a statement of a return's rows",
                     new=text.replace("  label l_ret__2\n", "  label l_ret__2\n  res := 2\n"))

    def test_statements_no_return_has(self):
        for row in ("f(p)", "p.v_int := 0", "inhale acc(p.v_int)", "unfold P(p)", "assume false", "label x", "goto l_ret__2",
                    "while (true)", "v_x__0 := 1", "t__0 := g()", "t__0, t__1 := h()"):
            with self.subTest(row=row):
                code, out = self.run_tool(new=self.edit("  assert res == 3\n", "  assert res == 3\n  %s\n" % row))
                self.assertEqual(code, 1, out)

    def test_goto_l_end_left_in_a_while(self):
        self.refused("`goto l_end` inside a while", new=self.edit("    goto l_ret__1\n  }\n  goto l_end",
                                                                  "    goto l_end\n  }\n  goto l_end"))

    def test_pre_landing_goto_dropped(self):
        self.refused("no `goto l_end` before the first landing",
                     new=self.edit("  assert false\n  goto l_end\n  label l_ret__1", "  assert false\n  label l_ret__1"))

    def test_landing_goto_dropped(self):
        self.refused("does not end in `goto l_end`", new=self.edit("  assert res == 3\n  goto l_end\n", "  assert res == 3\n"))

    def test_landing_after_label_l_end(self):
        text = self.edit("  label l_ret__2\n  assert res == 3\n  goto l_end\n  label l_end\n",
                         "  label l_end\n  label l_ret__2\n  assert res == 3\n  goto l_end\n")
        self.refused("after them", new=text)

    def test_jump_outside_a_loop(self):
        self.refused("is not inside a while", new=self.edit("    res := 2\n    goto l_ret__2\n  }\n", "  }\n  res := 2\n  goto l_ret__2\n"))

    def test_changed_headers(self):
        self.refused("not the base text", new=self.edit("requires acc(p.v_int)", "requires true"))
        first = "// expect: error assert:assertion.false @ L%s\n" % A
        second = "// expect: error postcondition:assertion.false @ L%s\n" % P
        self.refused_case("not the base text", "assert:assertion.false", "assert:assertion.other")
        self.refused_case("generator's order", first + second, second + first)
        self.refused_case("base has no line for", "@ L%s\n" % P, "@ L1000\n")
        self.refused_case("not the base text", first, "// expect: verified\n")
        self.refused_case("not the base text", "// a case\n", "// another\n")

    def test_missing_and_extra_file(self):
        self.refused("missing from the new tree", new_extra={"same.vpr": None, "same.vpr.map": None})
        self.refused("not in the base tree", new_extra={"b.vpr": "x\n"})

    def test_manifest_and_other_files(self):
        self.refused("MANIFEST: differs", new_extra={"MANIFEST": "run new\na.vpr\n"})

    def test_map_alone_changed(self):
        self.refused("same.vpr.map: differs, and its .vpr is identical", new_extra={"same.vpr.map": "1\tx\n"})

    def test_map_entries(self):
        first, second, rest = NEW_MAP.split("\n", 2)
        self.refused("not in line order", new_map="\n".join([second, first, rest]))
        self.refused("not the base map", new_map="\n".join([first, rest]))
        self.refused("not the base map", new_map=NEW_MAP.replace("message assert res == 3", "message other"))
        self.refused("base has no line for", new_map=NEW_MAP + "999\tassert.failed\tassert\tt.c\t1\t1\tm\n")

    def test_vpr_changed_without_a_landing(self):
        self.refused("has no landing", new_extra={"same.vpr": "method h()\n{\n  assert true\n}\n"})


if __name__ == "__main__":
    unittest.main()
