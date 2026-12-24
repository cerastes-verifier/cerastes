#!/usr/bin/env python3
"""S12 lint battery (plan table T-L): one change of the landings of a `.vpr`, then the lint over it.

usage: lint_battery.py --out DIR

A line is kept with its map entries, so a moved or exchanged line keeps its C position.  Every mutant is written to
DIR/<id>.vpr(.map); DIR/battery.txt says which the lint refused (and why, first problem) and which it judged CLEAN
(each CLEAN one needs a must-fail run, Silicon over the written text)."""
import argparse
import pathlib
import re
import sys

W = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(W / "scripts"))
import lint_viper as lv  # noqa: E402

FX = W / "scripts/testdata/returns"
TM = W / "build/s12/s1/test-mutator/moved-vpr"


def load(path):
    lines = path.read_text().split("\n")
    rows = [[t, []] for t in lines]
    for e in pathlib.Path(str(path) + ".map").read_text().split("\n"):
        if e.strip():
            n, rest = e.split("\t", 1)
            rows[int(n) - 1][1].append(rest)
    return rows


def dump(rows):
    text = "\n".join(t for t, _ in rows)
    mp = "".join(f"{n}\t{e}\n" for n, (_t, es) in enumerate(rows, start=1) for e in es)
    return text, mp


def find(rows, pred, start=0):
    return next(i for i in range(start, len(rows)) if pred(rows[i][0]))


def label(rows, k):
    return find(rows, lambda t: t == f"  label l_ret__{k}")


def landing(rows, k):
    """(index of the label, of its `goto l_end`)"""
    a = label(rows, k)
    return a, find(rows, lambda t: t == "  goto l_end", a)


def jump(rows, k):
    return find(rows, lambda t: t.strip() == f"goto l_ret__{k}")


def body(rows, k):
    a, e = landing(rows, k)
    return rows[a + 1:e]


def new(text):
    return [[text, []]]


def reindent(block, ind):
    return [[ind + t.lstrip(" ") if t.startswith("  ") else t, es] for t, es in block]


# --- the mutants: (id, source, what, function from rows to rows)
def exchange(i, j):
    def f(r):
        a, e = landing(r, i)
        c, d = landing(r, j)
        return r[:a + 1] + r[c + 1:d] + r[e:c + 1] + r[a + 1:e] + r[d:]
    return f


def copy_over(src, dst):
    def f(r):
        c, d = landing(r, dst)
        return r[:c + 1] + [list(x) for x in body(r, src)] + r[d:]
    return f


def drop_lines(k, pred, count=None):
    def f(r):
        a, e = landing(r, k)
        hit = [i for i in range(a + 1, e) if pred(r[i][0])]
        hit = hit if count is None else hit[-count:]
        assert hit, "no line to drop"
        return [x for i, x in enumerate(r) if i not in hit]
    return f


def drop_at(index_of):
    def f(r):
        i = index_of(r)
        return r[:i] + r[i + 1:]
    return f


def back_before_jump(k, pred):
    """Rows of landing k moved back before its `goto l_ret__k`."""
    def f(r):
        a, e = landing(r, k)
        hit = [i for i in range(a + 1, e) if pred(r[i][0])]
        assert hit
        moved = [r[i] for i in hit]
        rest = [x for i, x in enumerate(r) if i not in hit]
        j = jump(rest, k)
        ind = rest[j][0][:len(rest[j][0]) - len(rest[j][0].lstrip())]
        return rest[:j] + reindent(moved, ind) + rest[j:]
    return f


def add_to(k, *texts):
    def f(r):
        _a, e = landing(r, k)
        return r[:e] + [x for t in texts for x in new(t)] + r[e:]
    return f


def set_line(index_of, text):
    def f(r):
        i = index_of(r)
        return r[:i] + [[text(r[i][0]) if callable(text) else text, r[i][1]]] + r[i + 1:]
    return f


def swap_jumps(i, j):
    def f(r):
        a, b = jump(r, i), jump(r, j)
        r = [list(x) for x in r]
        r[a][0], r[b][0] = r[b][0], r[a][0]
        return r
    return f


def inside_loop(k):
    def f(r):
        a, e = landing(r, k)
        block, rest = r[a:e + 1], r[:a] + r[e + 1:]
        close = find(rest, lambda t: t == "  }", jump(rest, 1))
        return rest[:close] + block + rest[close:]
    return f


def after_end(k):
    def f(r):
        a, e = landing(r, k)
        block, rest = r[a:e + 1], r[:a] + r[e + 1:]
        end = find(rest, lambda t: t == "  label l_end")
        return rest[:end + 1] + block + rest[end + 1:]
    return f


def outside_loop(r):
    j = jump(r, 1)
    r = [list(x) for x in r]
    r[j][0] = "      assert true"
    close = find(r, lambda t: t == "  }", j)
    return r[:close + 1] + new("  goto l_ret__1") + r[close + 1:]


def old_shape(r):
    j = jump(r, 1)
    return r[:j] + new("      goto l_end") + r[j:]


def add_to_out_of_scope(r):
    a, e = landing(r, 1)
    moved = [list(x) for x in r[a + 1:e] if x[0].startswith(("  exhale ", "  assert forall ", "  assert perm(lvloc"))]
    c = label(r, 2)
    return r[:c + 1] + moved + r[c + 1:]


def fall_of_run(word):
    def f(r):
        a = label(r, 1)
        hit = [i for i in range(a) if word in r[i][0] and r[i][0].startswith("  assert")]
        assert hit
        return [x for i, x in enumerate(r) if i not in hit]
    return f


def run_left(word, keep=False):
    def f(r):
        a, e = landing(r, 1)
        hit = [i for i in range(a + 1, e) if word in r[i][0]]
        assert len(hit) == 3
        moved = [r[i] for i in hit]
        rest = list(r) if keep else [x for i, x in enumerate(r) if i not in hit]
        j = jump(rest, 1)
        return rest[:j] + reindent(moved, "      ") + rest[j:]
    return f


def fall_array_rows(r):
    a = label(r, 1)
    hit = [i for i in range(a) if r[i][0].startswith(("  exhale ", "  assert forall ", "  assert perm(lvloc"))]
    assert hit
    return [x for i, x in enumerate(r) if i not in hit]


def move_row_across(r):
    a, e = landing(r, 1)
    i = e - 1
    row = r[i]
    rest = r[:i] + r[i + 1:]
    c = label(rest, 2)
    return rest[:c + 1] + [row] + rest[c + 1:]


def leak_exhale(tok_and_lv):
    def f(r):
        v = next(m.group(1) for t, _ in r if (m := re.match(r"\s*(v_p__\d+) := ", t)))
        what = f"acc(loc(block_of({v}), (-1)).tok)" if tok_and_lv == "tok" else f"acc(lvloc(block_of({v})).lv)"
        return add_to(1, f"  exhale {what}")(r)
    return f


def leak_instance_exhale(r):
    return add_to(1, "  exhale acc(PL_node__0(v_n__1), write)")(r)


def fold_dropped(r):
    a, e = landing(r, 1)
    i = find(r, lambda t: t.startswith("  if (perm(PL_"), a)
    j = find(r, lambda t: t == "  }", i)
    return r[:i] + r[j + 1:]


def scoped(path_id):
    return FX / f"{path_id}.vpr"


def tm(name):
    return TM / f"loop_return_frame_{name}.c++20.vpr"


THREE, LEAK = tm("three_second"), tm("heap_leak")
REST = TM / "flip_own_list_loop_return_frame_rest_leak.c++20.vpr"
TWO, LIT, LITV, RO = (scoped(n) for n in ("two_returns", "literal", "literal_void", "read_only"))
ARR, ARRV, ARRB, ARRI, LIST = (scoped(n) for n in ("aggregate_array", "aggregate_array_value", "aggregate_array_body", "aggregate_array_if_block", "list_return"))


def is_perm_exit(t):
    return t.startswith(("  exhale ", "  assert forall ", "  assert perm(lvloc"))


def block_exit_dropped(r):
    """The exit at the end of an inner block, inside the loop (Audit L, F1)."""
    hit = [i for i, x in enumerate(r) if x[0].startswith(("      exhale ", "      assert forall ", "      assert perm(lvloc"))]
    assert hit
    return [x for i, x in enumerate(r) if i not in hit]


MUTANTS = [
    # structure
    ("jumps-swapped", TWO, "two landings' jumps exchanged", swap_jumps(1, 2)),
    ("jumps-doubled", TWO, "two jumps to one landing", set_line(lambda r: jump(r, 2), lambda t: t.replace("__2", "__1"))),
    ("no-jump", TWO, "a landing nobody jumps to", set_line(lambda r: jump(r, 3), "      assert true")),
    ("gap", TWO, "a numbering gap", lambda r: set_line(lambda x: label(x, 3), "  label l_ret__4")(set_line(lambda x: jump(x, 3), lambda t: t.replace("__3", "__4"))(r))),
    ("end-dropped", TWO, "a landing without its goto l_end", drop_at(lambda r: landing(r, 1)[1])),
    ("fall-dropped", TWO, "the goto l_end before the first landing dropped", drop_at(lambda r: label(r, 1) - 1)),
    ("in-loop", TWO, "a landing inside a loop", inside_loop(3)),
    ("after-end", TWO, "a landing after label l_end", after_end(3)),
    ("goto-outside", TWO, "goto l_ret__ outside loops", outside_loop),
    ("old-shape", TWO, "goto l_end inside a while", old_shape),
    # statements
    ("store", TWO, "a store in a landing", add_to(1, "  v_v__3.v_int := 0")),
    ("call", TWO, "a call in a landing", add_to(1, "  f_probe__0(p_b__0, p_c__1, p_n__2)")),
    ("inhale", TWO, "an inhale in a landing", add_to(1, "  inhale false // cerastes:inhale-ok mutant")),
    ("while", TWO, "a while in a landing", add_to(1, "  while (false)", "  {", "  }")),
    ("res", TWO, "res := in a landing", add_to(1, "  res := 1")),
    ("bare-fold", TWO, "a bare fold in a landing", add_to(1, "  fold acc(PL_node__0(p_b__0), write)")),
    ("exhale-in-if", TWO, "an exhale inside an if in a landing", add_to(1, "  if (res == 0) {", "    exhale acc(p_b__0.v_int)", "  }")),
    # rows: scope exits and holders
    ("array-exit-dropped", ARR, "an array's exit dropped from the landing that leaves it", drop_lines(1, is_perm_exit)),
    ("array-exit-dropped-v", ARRV, "the same, a value function", drop_lines(1, is_perm_exit)),
    ("array-exit-added", ARR, "an exit in an out-of-scope landing", add_to_out_of_scope),
    ("array-exit-added-v", ARRV, "the same, a value function", add_to_out_of_scope),
    ("array-fall-dropped", ARRB, "the fall-through's array rows dropped, void function", fall_array_rows),
    ("block-exit-dropped", ARRI, "the block-end exit of an inner block's array dropped inside the loop", block_exit_dropped),
    ("void-holder-fall-dropped", LITV, "the fall-through's run dropped, void holder", fall_of_run("LIT_1")),
    ("lit-run-dropped", LIT, "the holder's run dropped from the landing", drop_lines(1, lambda t: "LIT_1" in t)),
    ("ro-run-dropped", RO, "the read-only run dropped from the landing", drop_lines(1, lambda t: "GB_table" in t)),
    ("lit-run-left", LIT, "the holder's run left in the loop", run_left("LIT_1")),
    ("ro-run-left", RO, "the read-only run left in the loop", run_left("GB_table")),
    ("lit-run-copied", LIT, "a copy of the holder's run left in the loop", run_left("LIT_1", keep=True)),
    # rows: position
    ("row-across", THREE, "a row of landing 1 moved to landing 2", move_row_across),
    # rows that carry no structure: each CLEAN one needs a must-fail run
    ("bodies-exchanged", THREE, "two landings' bodies exchanged", exchange(1, 2)),
    ("body-copied", THREE, "body 1 copied over body 2", copy_over(1, 2)),
    ("row-dropped", THREE, "a plain row (the ensures) dropped from landing 2", drop_lines(2, lambda t: "res <= 10" in t)),
    ("row-back", THREE, "landing 2's rows moved back before its goto", back_before_jump(2, lambda t: t.startswith("  assert "))),
    ("struct-exit-dropped", TWO, "a struct local's exit exhales dropped from a landing", drop_lines(1, lambda t: t.startswith("  exhale "))),
    ("perm-row-dropped", TWO, "a permission row dropped from a landing", drop_lines(1, lambda t: "len(block_of(p_b__0)) == 1" in t)),
    ("fold-dropped", LIST, "the fold on demand dropped from a landing", fold_dropped),
    ("leak-tok-exhale", LEAK, "the leaked block's token exhaled in a landing", leak_exhale("tok")),
    ("leak-instance-exhale", REST, "the leaked rest's list instance exhaled in a landing", leak_instance_exhale),
    ("leak-lv-exhale", LEAK, "the leaked block's liveness cell exhaled in a landing", leak_exhale("lv")),
]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    out = pathlib.Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    report = []
    for src in sorted({m[1] for m in MUTANTS}):
        text, mp = dump(load(src))
        probs = lv.lint_vpr(text, mp, "x.vpr")
        assert not probs, (src, probs[:3])
    for mid, src, what, fn in MUTANTS:
        rows = load(src)
        mutated = fn([list(x) for x in rows])
        assert mutated != rows, mid
        text, mp = dump(mutated)
        (out / f"{mid}.vpr").write_text(text)
        (out / f"{mid}.vpr.map").write_text(mp)
        probs = lv.lint_vpr(text, mp, "x.vpr")
        verdict = "refused: " + re.sub(r"^x\.vpr:\d+: ", "", probs[0])[:170] if probs else "CLEAN"
        report.append(f"{mid}\t{src.stem}\t{what}\t{verdict}")
    (out / "battery.txt").write_text("\n".join(report) + "\n")
    print("\n".join(report))
    clean = [r.split("\t")[0] for r in report if r.endswith("\tCLEAN")]
    print(f"{len(report)} mutants, {len(report) - len(clean)} refused, {len(clean)} clean: {' '.join(clean)}")


if __name__ == "__main__":
    main()
