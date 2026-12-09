#!/usr/bin/env python3
"""S59 first group: a generator of hand-written-style Viper for the tree node of record 0073 (plan §2).

The output is Viper in the emitted style of record 0071 (as M4.5f4 built it) extended by items 2 to 14 of §2 for a
tree: the nullable unit, the guarded inserted unfold, the fold on demand with its rows, the sibling row, the pair row
with the second instance's null fold.  No inhale, no assume.  This file is the text of every shape; the fixtures
(gen_r.py, gen_t.py, gen_c.py) compose them.
"""

import os
import re

OUT = os.path.dirname(os.path.abspath(__file__))

PRED = "PL_tree__0"
VP = "v_ptr_struct_0_tree"
DP = "d_ptr_struct_0_tree"
KINDS = ["p", "p", "i"]  # member 0 left, 1 right, 2 value


def vf(k):
    return VP if KINDS[k] == "p" else "v_int"


def df(k):
    return DP if KINDS[k] == "p" else "d_int"


def cell(a, k):
    return f"loc(member({a}, {k}), 0)"


def cv(a, k):
    return f"{cell(a, k)}.{vf(k)}"


def cd(a, k):
    return f"{cell(a, k)}.{df(k)}"


def LV(a):
    return f"lvloc(block_of({a})).lv"


def TOK(a):
    return f"loc(block_of({a}), (-1)).tok"


def wfp(a):
    return (f"(({a} == null) || ((({a} == loc(block_of({a}), offset_of({a}))) && (0 <= offset_of({a}))) && "
            f"(offset_of({a}) <= len(block_of({a})))))")


def lens(a):
    return (f"((len(block_of({a})) == 1) && ((len(member({a}, 0)) == 1) && "
            f"((len(member({a}, 1)) == 1) && (len(member({a}, 2)) == 1))))")


def sz(a):
    return (f"((({a} != null) && (offset_of({a}) < len(block_of({a})))) ==> ((len(member({a}, 0)) == 1) && "
            f"((len(member({a}, 1)) == 1) && (len(member({a}, 2)) == 1))))")


def wfs(a):
    return f"{wfp(a)} && {sz(a)}"


def rng(e):
    return f"((((-2147483648)) <= {e}) && ({e} <= 2147483647))"


def unit(a):
    return f"acc({PRED}({a}), write) && (({a} != null) ==> acc({LV(a)}, write))"


def conj(parts):
    return "(" + " && ".join(f"({p})" for p in parts) + ")"


def cells_clause(a):
    parts = []
    for k in range(3):
        parts.append(f"acc({cv(a, k)})")
        parts.append(f"acc({cd(a, k)})")
        if KINDS[k] == "p":
            parts.append(f"{cd(a, k)} ==> ({wfs(cv(a, k))})")
        else:
            parts.append(f"{cd(a, k)} ==> {rng(cv(a, k))}")
    return parts


def block_atom(a, lv, flags):
    """the block site's clause (0055 item 3; `lv`: the liveness cell at write, as in a contract; `flags`: 'all' for the
    predicate body, 'links' for a site (the leaf cells of the closure), 'none' for free)"""
    parts = [f"{a} != null", wfp(a), f"offset_of({a}) == 0", f"acc({TOK(a)})", f"{TOK(a)}",
             f"lvloc(block_of({a})) == loc(block_of({a}), (-2))"]
    if lv:
        parts.append(f"acc({LV(a)})")
    parts.append(lens(a))
    parts += cells_clause(a)
    if flags == "all":
        parts += [cd(a, k) for k in range(3)]
    elif flags == "links":
        parts += [cd(a, 0), cd(a, 1)]
    return conj(parts)


def predicate_decl():
    p = "p"
    parts = [f"{p} != null", wfp(p), f"offset_of({p}) == 0", f"acc({TOK(p)})", f"{TOK(p)}",
             f"lvloc(block_of({p})) == loc(block_of({p}), (-2))", lens(p)]
    parts += cells_clause(p)
    parts += [cd(p, k) for k in range(3)]
    parts.append(unit(cv(p, 0)))
    parts.append(unit(cv(p, 1)))
    return ("// C/C++ predicate `struct tree` (the tree its `left` and `right` own: cerastes's own node predicate, record 0073 "
            "item 2; nullable, two nested units, no value clause)\n"
            f"predicate {PRED}(p: Ref) {{\n  (p != null) ==> {conj(parts)}\n}}\n")


HEADER_FIELDS = """// the memory model (decision 0032 item 5, decision 0028 item 2): one value field and one flag field per cell type, the liveness cell
field v_int: Int
field d_int: Bool
field v_ptr_struct_0_tree: Ref
field d_ptr_struct_0_tree: Bool
field tok: Bool
field lv: Bool

// cerastes:domain-ok 0028
domain Block {
  function loc(b: Block, i: Int): Ref
  function len(b: Block): Int
  function block_of(r: Ref): Block
  function offset_of(r: Ref): Int
  function member(r: Ref, k: Int): Block
  function parent_of(b: Block): Ref
  function index_of(b: Block): Int
  function lvloc(b: Block): Ref
  // cerastes:axiom-ok 0033
  axiom loc_inv { forall b: Block, i: Int :: { loc(b, i) } block_of(loc(b, i)) == b && offset_of(loc(b, i)) == i }
  // cerastes:axiom-ok 0034
  axiom loc_nonnull { forall b: Block, i: Int :: { loc(b, i) } loc(b, i) != null }
  // cerastes:axiom-ok 0035
  axiom member_inv { forall r: Ref, k: Int :: { member(r, k) } parent_of(member(r, k)) == r && index_of(member(r, k)) == k }
  // cerastes:axiom-ok 0036
  axiom member_lv { forall r: Ref, k: Int :: { lvloc(member(r, k)) } lvloc(member(r, k)) == lvloc(block_of(r)) }
}
"""


def indent(lines, n=1):
    pad = "  " * n
    return [pad + l for l in lines]


# ---------------------------------------------------------------- rows

def rows_block(a, g):
    """the block rows of a hand-over of the node `a` (0071 item 8; unguarded first row, then under g)"""
    def G(e):
        return f"assert {g} ==> ({e})"
    # the baseline's emitted fold on demand (build/m4.5f5/s1/base/vpr/tests/memory/own_list_stack.c.c++20.vpr) has no unguarded wf row
    L = [G(wfp(a)),
         G(f"!((perm({TOK(a)}) != write) || (!{TOK(a)}))"),
         G(f"offset_of({a}) == 0"),
         G(f"lvloc(block_of({a})) == loc(block_of({a}), (-2))"),
         G(lens(a))]
    for k in range(3):
        L.append(G(f"!((perm({cv(a, k)}) != write) || (perm({cd(a, k)}) != write))"))
        L.append(G(cd(a, k)))
        if KINDS[k] == "p":
            L.append(G(f"{cd(a, k)} ==> ({wfs(cv(a, k))})"))
        else:
            L.append(G(f"{cd(a, k)} ==> {rng(cv(a, k))}"))
    return L


def fod(a, label, second=False, sibling=True, empty_blocks=True, mark=None, marks=None, fold_mark=None):
    """fold on demand over `a` (0073 item 8): per link the empty-instance block, the held row, the liveness row; then the
    sibling row; then the fold.  `second`: item 6, the instance's own empty instance first.  `mark`: a marker name for
    the line of the sibling row, `held_mark` is not needed."""
    g = f"({a} != null)"
    L = [f"// permission/fold on demand ({label}): the rows below speak of the hand-over; the nested row is a plain held row"]
    if second:
        L += [f"// item 6: the second instance of a predicate makes its own empty instance first (no row)",
              f"if ({a} == null) {{", f"  fold acc({PRED}(null), write)", "}"]
    body = rows_block(a, g)
    marks = marks or {}
    for key, name in marks.items():
        if key == "tok":
            body[1] += f" //@{name}"
    for k in (0, 1):
        if empty_blocks:
            body += [f"if (({a} != null) && (perm({cv(a, k)}) > none) && ({cv(a, k)} == null)) {{",
                     f"  fold acc({PRED}(null), write)", "}"]
        body.append(f"assert {g} ==> (perm({PRED}({cv(a, k)})) >= write)" + (f" //@{marks['held%d' % k]}" if 'held%d' % k in marks else ""))
        body.append(f"assert {g} ==> (({cv(a, k)} != null) ==> (perm({LV(cv(a, k))}) == write))" + (f" //@{marks['live%d' % k]}" if 'live%d' % k in marks else ""))
    if sibling:
        row = f"assert {g} ==> (({cv(a, 0)} == null) || ({cv(a, 0)} != {cv(a, 1)}))"
        if mark:
            row += f" //@{mark}"
        body.append(row)
    body.append(f"fold acc({PRED}({a}), write)" + (f" //@{fold_mark}" if fold_mark else ""))
    L.append(f"if (perm({PRED}({a})) < write) {{")
    L += indent(body)
    L.append("}")
    L.append(f"assert perm({PRED}({a})) >= write")
    L.append(f"assert {g} ==> (perm({LV(a)}) == write)")
    return L


def pair_row(a, b, mark=None):
    s = f"assert ({a} == null) || ({a} != {b})"
    if mark:
        s += f" //@{mark}"
    return [f"// permission: the tree `{a}` owns and the tree `{b}` owns are one tree (item 6: an empty tree holds nothing)", s]


def sep_row(a, q):
    return [f"// permission: the tree {a} owns shares a block with a site of this clause list",
            f"assert ({a} != null) ==> (block_of({a}) != block_of({q}))"]


def unfold_ins(a):
    return [f"// inserted unfold (cell-tested guard; no row; unfold.failed stays internal)",
            f"if ((({a} != null) && (perm({cv(a, 0)}) == none)) && (perm({PRED}({a})) >= write)) {{",
            f"  unfold acc({PRED}({a}), write)", "}"]


def free_rows(a):
    g = f"(!({a} == null))"
    def G(e):
        return f"assert {g} ==> ({e})"
    L = [f"assert {wfs(a)}", G(wfp(a)),
         G(f"!((perm({TOK(a)}) != write) || (!{TOK(a)}))"),
         G(f"offset_of({a}) == 0"),
         G(f"lvloc(block_of({a})) == loc(block_of({a}), (-2))"),
         G(f"perm({LV(a)}) == write"),
         G(lens(a))]
    for k in range(3):
        L.append(G(f"!((perm({cv(a, k)}) != write) || (perm({cd(a, k)}) != write))"))
        if KINDS[k] == "p":
            L.append(G(f"{cd(a, k)} ==> ({wfs(cv(a, k))})"))
        else:
            L.append(G(f"{cd(a, k)} ==> {rng(cv(a, k))}"))
    return L


# ---------------------------------------------------------------- a method builder

class M:
    def __init__(self, name, params, rets=None, reqs=(), enss=(), dec="", comment="", structs=""):
        self.name, self.params, self.rets = name, params, rets or []
        self.reqs, self.enss, self.dec = list(reqs), list(enss), dec
        self.comment, self.structs = comment, structs
        self.vars = []
        self.b = []
        self.nt = 0

    def tmp(self, typ="Ref"):
        n = f"t__{self.nt}"
        self.nt += 1
        self.vars.append((n, typ))
        return n

    def var(self, n, typ="Ref"):
        self.vars.append((n, typ))
        return n

    def add(self, *ls):
        for l in ls:
            if isinstance(l, (list, tuple)):
                self.add(*l)
            elif "\n" in l:
                self.b.extend(l.split("\n"))
            else:
                self.b.append(l)

    # --- statements
    def copy_ptr(self, dst, src):
        self.add(f"assert ({src} != null) ==> (perm({LV(src)}) > none)", f"{dst} := {src}")

    def load_ptr(self, dst, a, k):
        t = self.tmp()
        self.add(f"assert {a} != null", f"assert perm({cv(a, k)}) > none", f"assert {cd(a, k)}",
                 f"{t} := {cv(a, k)}")
        self.copy_ptr(dst, t)

    def load_int(self, dst, a):
        self.add(f"assert {a} != null", f"assert perm({cv(a, 2)}) > none", f"assert {cd(a, 2)}", f"{dst} := {cv(a, 2)}")

    def store_ptr(self, a, k, val, mark=None):
        t = self.tmp()
        self.add(f"assert {a} != null", f"{t} := {cell(a, k)}",
                 f"assert !((perm({t}.{VP}) != write) || (perm({t}.{DP}) != write))",
                 "// permission: owning field receives a pointer that is neither the start of a block the function holds nor a tree it holds")
        row = (f"if (!(({val} != null) ==> (((offset_of({val}) == 0) && (perm({TOK(val)}) == write)) || "
               f"(perm({PRED}({val})) >= write)))) {{")
        self.add(row, "  assert false" + (f" //@{mark}" if mark else ""), "}")
        self.add(f"{t}.{VP} := {val}", f"{t}.{DP} := true")

    def store_int(self, a, val):
        t = self.tmp()
        self.add(f"assert {a} != null", f"{t} := {cell(a, 2)}",
                 f"assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))",
                 f"{t}.v_int := {val}", f"{t}.d_int := true")

    def malloc(self, v):
        t = self.tmp()
        self.add(f"{t} := f_malloc__7()", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"{v} := {t}",
                 f"assert ({v} != null) ==> (perm({LV(v)}) > none)",
                 f"if ((({v} == null) ? 1 : 0) != 0) {{", "  f_abort__9()", "}", f"assert {v} != null")

    def call_unit(self, callee, args, a, label="call", dst=None, second=False, mark=None, fod_mark=None, marks=None):
        """a call whose one unit argument is `a`: fold on demand, then the call"""
        self.add(fod(a, label, second=second, mark=fod_mark, marks=marks))
        call = f"{callee}({', '.join(args)})"
        if dst:
            call = f"{dst} := {call}"
        self.add(call + (f" //@{mark}" if mark else ""))

    def sub(self, header, fn, footer="}"):
        saved = self.b
        self.b = []
        fn()
        inner = self.b
        self.b = saved
        self.add(header, indent(inner), footer)

    def ifelse(self, cond, f1, f2=None):
        self.sub(f"if ({cond}) {{", f1, "}" if f2 is None else "} else {")
        if f2 is not None:
            saved = self.b
            self.b = []
            f2()
            inner = self.b
            self.b = saved
            self.add(indent(inner), "}")

    # --- rendering
    def render(self, decl=False):
        L = []
        if self.comment:
            L.append(f"// {self.comment}")
        sig = f"method {self.name}({', '.join(f'{p}: {t}' for p, t in self.params)})"
        if self.rets:
            sig += f" returns ({', '.join(f'{p}: {t}' for p, t in self.rets)})"
        if self.structs:
            sig += f" // cerastes:struct-types {self.structs}"
        L.append(sig)
        for r in self.reqs:
            L.append(f"  requires {r}")
        for e in self.enss:
            L.append(f"  ensures {e}")
        L.append(f"  decreases{(' ' + self.dec) if self.dec else ''}")
        if decl:
            return L
        L.append("{")
        for n, t in self.vars:
            L.append(f"  var {n}: {t}")
        L += indent(self.b)
        L.append("}")
        return L


def leak_rows(exempt):
    """the end row at a function's end or a back edge (0071 item 12; no site, so no token exemption)"""
    ex = " || ".join([f"(x == {e})" for e in exempt]) if exempt else "false"
    return [f"assert forperm t: Ref [t.tok] :: false", f"assert forperm x: Ref [{PRED}(x)] :: (x == null) || {ex}"]


def epilogue(exempt):
    return ["goto l_end", "assert false", "label l_end"] + leak_rows(exempt)


def trusted():
    """malloc, abort, free for struct tree (the vlibc contracts as the encoder writes them)"""
    mal = ["// C/C++ function `malloc`",
           "// cerastes:trusted-contract vlibc: malloc returns NULL or the start of a new allocation of size bytes, its contents indeterminate (C23 7.24.3.6); typed view: one struct tree (16 bytes), decision 0047",
           "method f_malloc__7() returns (res: Ref) // cerastes:struct-types res=struct_0_tree",
           f"  ensures {wfs('res')}",
           f"  ensures (!(res == null)) ==> ({block_atom('res', True, 'none')})",
           "  decreases _", ""]
    ab = ["// C/C++ function `abort`", "// cerastes:trusted-contract vlibc: abort never returns (C23 7.24.4.1)",
          "method f_abort__9()", "  ensures false", "  decreases _", ""]
    fr = ["// C/C++ function `free`",
          "// cerastes:trusted-contract vlibc: free ends the allocation ptr is the start of; free(NULL) does nothing (C23 7.24.3.3); typed view: one struct tree (16 bytes), decision 0047",
          "method f_free__8(p_ptr__0: Ref) // cerastes:struct-types p_ptr__0=struct_0_tree",
          f"  requires {wfs('p_ptr__0')}",
          f"  requires (!(p_ptr__0 == null)) ==> ({block_atom('p_ptr__0', True, 'none')})",
          "  decreases _", ""]
    return mal + ab + fr


# ---------------------------------------------------------------- a fixture

class Fixture:
    """`expects`: list of (marker, category) for errors, or [] for verified.  Markers are the `//@name` tags of lines."""

    def __init__(self, fname, desc, expects=()):
        self.fname, self.desc, self.expects = fname, desc, list(expects)
        self.sections = [predicate_decl()]

    def add(self, lines):
        self.sections.append("\n".join(lines) + "\n")

    def write(self):
        head = []
        n_exp = max(1, len(self.expects))
        desc = [f"// {d}" for d in self.desc]
        common = ["// S59 hand-written fixture of record 0073's target shapes (plan .claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md section 2 items 2 to 14), in the emitted style of record 0071 (tests/viper-smoke/memory/s58_*.vpr): the tree predicate, the unit, the guarded inserted unfold, the fold on demand with its rows, the sibling row, the pair row with the second instance's null fold, the leak rows.",
                  "// (hand-written spike fixture, generated by build/m4.5f5/s1/s59/gen_*.py, not emitted by the tool and not checked by lint_viper.py; no `define`: every row is expanded as lowering will write it; no inhale or assume; no wf methods)"]
        header_len = n_exp + len(desc) + len(common)
        body = HEADER_FIELDS + "\n" + "\n".join(self.sections)
        lines = body.split("\n")
        marks = {}
        out_lines = []
        for i, l in enumerate(lines):
            m = re.search(r" //@(\w+)\s*$", l)
            if m:
                marks[m.group(1)] = header_len + i + 1
                l = l[:m.start()]
            out_lines.append(l)
        if self.expects:
            ex = [f"// expect: error {cat} @ L{marks[mk]}" for mk, cat in self.expects]
        else:
            ex = ["// expect: verified"]
        text = "\n".join(ex + desc + common + out_lines)
        with open(os.path.join(OUT, self.fname), "w") as f:
            f.write(text)
        return marks


def two_units(a, b, label, marks_a=None, marks_b=None, pair_mark=None, null_fold=True):
    """two instances in one clause list (item 6): the first as before, the second with its own empty instance first, the pair row"""
    return fod(a, label, marks=marks_a) + fod(b, label, second=null_fold, marks=marks_b) + pair_row(a, b, mark=pair_mark)


def site_rows(a):
    """the rows of a block site over a tree node (the closure covers the two link leaf cells)"""
    L = [f"assert {a} != null", f"assert {wfp(a)}", f"assert !((perm({TOK(a)}) != write) || (!{TOK(a)}))",
         f"assert offset_of({a}) == 0", f"assert lvloc(block_of({a})) == loc(block_of({a}), (-2))",
         f"assert perm({LV(a)}) == write", f"assert {lens(a)}"]
    for k in range(3):
        L.append(f"assert !((perm({cv(a, k)}) != write) || (perm({cd(a, k)}) != write))")
        if KINDS[k] == "p":
            L.append(f"assert {cd(a, k)} ==> ({wfs(cv(a, k))})")
        else:
            L.append(f"assert {cd(a, k)} ==> {rng(cv(a, k))}")
    L += [f"assert {cd(a, 0)}", f"assert {cd(a, 1)}"]
    return L


def site_contract(p):
    return [wfs(p), block_atom(p, True, "links"), unit(cv(p, 0)), unit(cv(p, 1))]


def site_hand_over(a, label, pair_mark=None, marks_a=None, marks_b=None, null_fold=True):
    """a site over the tree node `a` at a call or a return: the site's rows, the separation rows, the two units, the pair row"""
    return (site_rows(a) + sep_row(cv(a, 0), a) + sep_row(cv(a, 1), a)
            + two_units(cv(a, 0), cv(a, 1), label, pair_mark=pair_mark, marks_a=marks_a, marks_b=marks_b, null_fold=null_fold))


def site_leaks(a):
    return [f"assert forperm t: Ref [t.tok] :: (offset_of({a}) == 0) && (t == loc(block_of({a}), (-1)))",
            f"assert forperm x: Ref [{PRED}(x)] :: (x == null) || (x == exm_L0) || (x == exm_L1)"]


def site_exm(m, a):
    m.var("exm_L0")
    m.var("exm_L1")
    m.add(f"exm_L0 := (perm({cv(a, 0)}) > none) ? {cv(a, 0)} : null", f"exm_L1 := (perm({cv(a, 1)}) > none) ? {cv(a, 1)} : null")
