#!/usr/bin/env python3
"""T-S for F1a, session 2 (M4.5e3): the two fixtures session 1 left, and the probes of record 0082 item 5.
Usage: gen_ts2.py <prelude.vpr> <outdir>.  Helpers (helpers.py) are session 1's gen_ts.py without its fixtures.
Hand-built text, not emitted by the tool, not linted, no inhale or assume."""
import itertools
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from helpers import (AND, HI, LO, OUT, P, Q, Struct, WF_PRE, alloc, atoms, caller, cmpi, domain, elem, emit as _emit,
                     ge, gname, guard_lt, le, leaf, method, off, ro, wf_frame, wf_head, writes)

os.makedirs(OUT, exist_ok=True)


def asst(tag, pre, inner):
    return f"  assert ({pre}) ==> ({inner}) //{tag}"


def emit(name, expect, comment, parts):
    _emit(name, expect, comment, parts)


def struct_n(k):
    return Struct([((j,), "int") for j in range(k)], [((), j) for j in range(k)])


# =============================================================== (1) the product of sets in f__wf, every leaf read in both states
STATES = ("post", "pre")


def clause(m, classes, hi, body):
    """classes: list of (c, [leaf paths]); body(v) with v(j, path, state) -> term.  Returns (text, number of sets)."""
    qs = [f"q{j}" for j in range(len(classes))]
    choices = [[f"{gname(m, 'p', path, st)}({qs[j]})" for path in ls for st in STATES] for j, (_, ls) in enumerate(classes)]
    sets = list(itertools.product(*choices))
    trig = " ".join("{ " + ", ".join(s) + " }" for s in sets)
    iv = f"(q0 - {off('p')})"
    parts = [f"(({LO} <= {iv}) && ({iv} <= {HI}))"]
    for j, (c, _) in enumerate(classes[1:], 1):
        s = f"({off('p')} + {iv})"
        if c:
            s = f"({s} + {c})"
        parts.append(f"(q{j} == {s})")
    ante = AND(*parts)
    decl = ", ".join(f"{q}: Int" for q in qs)
    g = guard_lt("0", hi)(iv)

    def v(j, path, st):
        return f"{gname(m, 'p', path, st)}(q{j})"

    return f"(forall {decl} :: {trig} {ante} ==> ({g} || ({body(v)})))", len(sets)


def frames(m, classes, hi):
    """the framing rows: one per (class, leaf, state read), each with one set per state the class reads that leaf in"""
    out = []
    iv_of = lambda j, c: f"(q{j} - {off('p')})" if c == 0 else f"((q{j} - {off('p')}) - {c})"
    for j, (c, ls) in enumerate(classes):
        for path in ls:
            for st in STATES:
                q = f"q{j}"
                iv = iv_of(j, c)
                g = guard_lt("0", hi)(iv)
                sets = " ".join(f"{{ {gname(m, 'p', path, s)}({q}) }}" for s in STATES)
                ante = f"(({LO} <= {iv}) && ({iv} <= {HI})) && (!{g})"
                out.append(asst(f"W p[+{c}].{path[0]}_{st}", WF_PRE(["p"]), f"forall {q}: Int :: {sets} ({ante}) ==> {wf_frame('p', q)}"))
    return out


def keeps(m, leaves):
    return [f"  requires forall s: Int :: {{ {gname(m, 'p', path, 'post')}(s) }} {{ {gname(m, 'p', path, 'pre')}(s) }} (({off('p')} <= s) && (s < ({off('p')} + n))) ==> ({gname(m, 'p', path, 'post')}(s) == {gname(m, 'p', path, 'pre')}(s))"
            for path in leaves]


def wf_product(fname, m, leaves, classes, hi, minn, body, scalars, div, keep=False):
    """scalars: list of (tag, path, state, k): a scalar ghost of p[k].<path> in `state`, tied to the leaf's ghost at slot off + k"""
    paths = [(l,) for l in range(leaves)]
    gs = [(gname(m, "p", path, st), "int") for path in paths for st in STATES]
    sc = [(f"hv_{t}_{st}", "int") for t, path, st, k in scalars]
    ties = [(gname(m, "p", path, st), "p", str(k), f"hv_{t}_{st}") for t, path, st, k in scalars]
    cl, nsets = clause(m, classes, hi, body)
    pre = WF_PRE(["p"])
    prior = AND(pre, f"(n >= {minn})", pre, cl)
    r = frames(m, classes, hi)
    for _, _, _, k in scalars:
        r += [asst(f"P{k}", AND(pre, f"(n >= {minn})"), f"({off('p')} <= {off('p')} + {k}) && ({off('p')} + {k} < {off('p')} + n)")]
    r += [asst("DIV", prior, div)]
    extra = keeps(m, paths) if keep else []
    dom = domain(f"Hvq_{m}", [f"{g}(s: Int): Int" for g, _ in gs])
    return dom + wf_head(fname, ["p"], gs, sc, ties, extra) + r + ["}", ""], nsets


def le_(a, b):
    return f"({a} <= {b})"


def build_c3(name, expect, note, div, keep=False, extra=0):
    m = "f_eight__0"
    classes = [(0, [(0,), (1,)]), (1, [(0,), (1,)]), (2, [(0,), (1,)])]

    def body(v):
        c = []
        for k in (0, 1):
            x = (k,)
            c += [le_(v(j, x, "pre"), v(j, x, "post")) for j in range(3)]
            c += [le_(v(0, x, "post"), v(1, x, "post")), le_(v(1, x, "post"), v(2, x, "post"))]
        return AND(*c)

    sc = [("p2x", (0,), "post", 2), ("p0xo", (0,), "pre", 0), ("p1x", (0,), "post", 1), ("p2xo", (0,), "pre", 2), ("p0x", (0,), "post", 0)]
    sc += [(f"e{k}{leaf_}{st}", (leaf_,), st, k) for k in range(3, extra) for leaf_ in (0, 1) for st in STATES]
    parts, n = wf_product(f"{m}__wf", m, 2, classes, "(n - 2)", max(3, extra), body, sc, div, keep)
    assert n == 64, n
    emit(name, expect, note + f" [{n} sets]", parts)


def build_c1(name, expect, note, div):
    m = "f_one__0"
    paths = [(k,) for k in range(8)]
    classes = [(0, paths)]

    def body(v):
        return AND(*[le_(v(0, k, "pre"), v(0, k, "post")) for k in paths] + [le_(v(0, paths[k], "post"), v(0, paths[k + 1], "post")) for k in range(7)])

    sc = [("m7", (7,), "post", 0), ("m0o", (0,), "pre", 0), ("m7o", (7,), "pre", 0), ("m0", (0,), "post", 0)]
    parts, n = wf_product(f"{m}__wf", m, 8, classes, "n", 1, body, sc, div)
    assert n == 16, n
    emit(name, expect, note + f" [{n} sets]", parts)


def build_c2(name, expect, note, div):
    m = "f_two__0"
    a = [(k,) for k in range(4)]
    b = [(k,) for k in range(2)]
    classes = [(0, a), (1, b)]

    def body(v):
        c = [le_(v(0, k, "pre"), v(0, k, "post")) for k in a] + [le_(v(1, k, "pre"), v(1, k, "post")) for k in b]
        c += [le_(v(0, k, "post"), v(1, k, "post")) for k in b]
        return AND(*c)

    sc = [("p1", (0,), "post", 1), ("p0o", (0,), "pre", 0), ("p1o", (0,), "pre", 1), ("p0", (0,), "post", 0)]
    parts, n = wf_product(f"{m}__wf", m, 4, classes, "(n - 1)", 2, body, sc, div)
    assert n == 32, n
    emit(name, expect, note + f" [{n} sets]", parts)


build_c3("p64_wf", "verified", "(1) 3 binders x 2 leaves x 2 states: the divisor p[2].x - old(p[0].x) + 1 is at least 1 by the clause", "((hv_p2x_post - hv_p0xo_pre) + 1) != 0")
build_c3("p64_wf_fail", "errors 1", "(1) twin: the divisor old(p[2].x) - p[0].x + 1 may be 0 (old p[2].x and p[0].x are unrelated)", "((hv_p2xo_pre - hv_p0x_post) + 1) != 0")
build_c3("p64_keep_wf", "verified", "(1) the same 64 sets with fact (d) per leaf (a reads atom), worst case of facts", "((hv_p2x_post - hv_p0xo_pre) + 1) != 0", keep=True)
build_c3("p64_keep_wf_fail", "errors 1", "(1) twin of the keep variant: the divisor p[0].x - p[2].x + 1 may be 0", "((hv_p0x_post - hv_p2x_post) + 1) != 0", keep=True)
build_c3("p64_slots12_wf", "verified", "(1) 64 sets with scalar reads of both leaves in both states at 12 slots (more ground terms to match)", "((hv_p2x_post - hv_p0xo_pre) + 1) != 0", extra=12)
build_c3("p64_slots12_wf_fail", "errors 1", "(1) twin at 12 slots", "((hv_p2xo_pre - hv_p0x_post) + 1) != 0", extra=12)
build_c1("p16_wf", "verified", "(1) 1 binder x 8 leaves x 2 states", "((hv_m7_post - hv_m0o_pre) + 1) != 0")
build_c1("p16_wf_fail", "errors 1", "(1) twin: old(m7) - m0 + 1 may be 0", "((hv_m7o_pre - hv_m0_post) + 1) != 0")
build_c2("p32_wf", "verified", "(1) 2 binders, 4 x 2 leaves x 2 states", "((hv_p1_post - hv_p0o_pre) + 1) != 0")
build_c2("p32_wf_fail", "errors 1", "(1) twin: old(p[1].m0) - p[0].m0 + 1 may be 0", "((hv_p1o_pre - hv_p0_post) + 1) != 0")


# =============================================================== (2) a row whose path reads another leaf of its class
U, V = (0,), (1,)
QS = Struct([(U, "bool"), (V, "int")], [((), 0), ((), 1)])
IV = f"(q0 - {off('p')})"
RNG = f"(({LO} <= {IV}) && ({IV} <= {HI}))"
NARROW = lambda q: f"(offset_of({elem('p', q)}) < ({off('p')} + (n - 1)))"


def gq(m, path):
    return gname(m, "p", path, "pre")


def wf_path(name, expect, note, sets, lim, later=False, later_lim=False):
    """lim: the earlier requires clause `used(i) ==> i < n - 1`; the framing row of .v has a site over n - 1 elements only"""
    m = "f_path__0"
    gu, gv = gq(m, U), gq(m, V)
    g = guard_lt("0", "n")(IV)
    path = f"(!{g}) && {gu}(q0)"
    lim_cl = f"(forall q0: Int :: {{ {gu}(q0) }} {RNG} ==> ({g} || ((!{gu}(q0)) || ({IV} < (n - 1)))))"
    g_cl = f"(forall q0: Int :: {{ {gu}(q0) }} {{ {gv}(q0) }} {RNG} ==> ({g} || ((!{gu}(q0)) || ({gv}(q0) >= 0))))"
    pre = WF_PRE(["p"])
    prior = AND(pre, lim_cl) if lim else pre
    ssel = {"both": f"{{ {gv}(q0) }} {{ {gu}(q0) }}", "v": f"{{ {gv}(q0) }}", "u": f"{{ {gu}(q0) }}"}[sets]
    frame_v = AND(wf_frame("p", "q0"), NARROW("q0"))
    r = [asst("W used", prior, f"forall q0: Int :: {{ {gu}(q0) }} ({RNG} && (!{g})) ==> {wf_frame('p', 'q0')}"),
         asst("W v", prior, f"forall q0: Int :: {ssel} ({RNG} && {path}) ==> {frame_v}")]
    scal, ties, args = [], [], []
    if later:
        # a later ground row that has only used(k) to go on: what the proven row .v's second set is for
        r += [asst("LATER", AND(prior if later_lim else pre, "(0 <= hv_k_pre)", "(hv_k_pre < n)", "hv_uk_pre"), NARROW(f"{off('p')} + hv_k_pre"))]
        scal = [("hv_uk_pre", "bool"), ("hv_k_pre", "int")]
        ties = [(gu, "p", "hv_k_pre", "hv_uk_pre")]
    dom = domain(f"Hvq_{m}", [f"{gu}(s: Int): Bool", f"{gv}(s: Int): Int"])
    emit(name, expect, note, dom + wf_head(f"{m}__wf", ["p"], [(gu, "bool"), (gv, "int")], scal, ties) + r + ["}", ""])


wf_path("path_wf_both", "verified", "(2) f__wf: .v's framing row (path reads used) with the sets of item 3, {v} {used}; .v's site covers n - 1 elements, proved through the earlier clause", "both", True)
wf_path("path_wf_vonly", "verified", "(2) the same with only .v's set", "v", True)
wf_path("path_wf_uonly", "verified", "(2) the same with only .used's set", "u", True)
wf_path("path_wf_both_fail", "errors 1", "(2) twin: without the earlier clause .v is unframed at i = n - 1 where used holds", "both", False)
wf_path("path_wf_vonly_fail", "errors 1", "(2) twin, only .v's set", "v", False)
wf_path("path_wf_later_both", "errors 1", "(2) a later row with used(k) alone and WITHOUT the earlier clause in its prior (predicted verified before the first run: wrong, the proven row is assumed only under its own prior)", "both", True, later=True)
wf_path("path_wf_later_prior_both", "verified", "(2) the later row in the lowering's shape (the earlier clause in its prior), {v} {used}", "both", True, later=True, later_lim=True)
wf_path("path_wf_later_prior_vonly", "verified", "(2) the same, only .v's set", "v", True, later=True, later_lim=True)
wf_path("path_wf_later_vonly", "errors 1", "(2) the same with only .v's set in the proven row: no term of v at k, so nothing instantiates it", "v", True, later=True)


def m_path(name, expect, note, sets, lim):
    """a method: heap reads; the path reads .used by a heap read; .v's framing row as a pure condition of the slot"""
    ub = leaf("p", "q0", U)
    vb = leaf("p", "q0", V)
    g = guard_lt("0", "n")(IV)
    frm = f"(((block_of({elem('p', 'q0')}) == block_of(p)) && ({off('p')} <= offset_of({elem('p', 'q0')}))) && (offset_of({elem('p', 'q0')}) < ({off('p')} + n)))"
    lim_cl = f"(forall q0: Int :: {{ {ub} }} {RNG} ==> ({g} || ((!({frm} ? {ub}.v_bool : false)) || ({IV} < (n - 1)))))"
    ssel = {"both": f"{{ {vb} }} {{ {ub} }}", "v": f"{{ {vb} }}", "u": f"{{ {ub} }}"}[sets]
    used_read = f"({frm} ? {ub}.v_bool : false)"
    body = [f"  assert forall q0: Int :: {ssel} ({RNG} && ((!{g}) && {used_read})) ==> {AND(frm, NARROW('q0'))} //W v"]
    emit(name, expect, note, method("f_m", QS, [("p", "amt_0")], ro(QS), ["1 < n"] + ([lim_cl] if lim else []), [], body))


m_path("path_m_both", "verified", "(2) method: .v's framing row with heap path, sets {v} {used}", "both", True)
m_path("path_m_vonly", "verified", "(2) method: the same with only .v's set", "v", True)
m_path("path_m_uonly", "verified", "(2) method: the same with only .used's set", "u", True)
m_path("path_m_both_fail", "errors 1", "(2) twin: without the earlier clause", "both", False)
m_path("path_m_vonly_fail", "errors 1", "(2) twin: without the earlier clause, only .v's set", "v", False)


def call_path(name, expect, note, sets, bad):
    """the caller's row: the callee's requires clause `!used || v >= 0` asserted at the call, over the caller's array"""
    ub, vb = leaf("v", "q0", U), leaf("v", "q0", V)
    iv = f"(q0 - {off('v')})"
    rng_ = f"(({LO} <= {iv}) && ({iv} <= {HI}))"
    g = guard_lt("0", "3")(iv)
    frm = f"(((block_of({elem('v', 'q0')}) == block_of(v)) && ({off('v')} <= offset_of({elem('v', 'q0')}))) && (offset_of({elem('v', 'q0')}) < ({off('v')} + 3)))"
    ssel = {"both": f"{{ {ub} }} {{ {vb} }}", "v": f"{{ {vb} }}", "u": f"{{ {ub} }}"}[sets]
    cl = (f"(forall q0: Int :: {ssel} {rng_} ==> ({g} || ((!({frm} ? {ub}.v_bool : false)) || (({frm} ? {vb}.v_int : 0) >= 0))))")
    p_ub, p_vb = leaf("p", "q0", U), leaf("p", "q0", V)
    pfrm = f"(((block_of({elem('p', 'q0')}) == block_of(p)) && ({off('p')} <= offset_of({elem('p', 'q0')}))) && (offset_of({elem('p', 'q0')}) < ({off('p')} + n)))"
    pcl = (f"(forall q0: Int :: {{ {p_ub} }} {{ {p_vb} }} {RNG} ==> ({guard_lt('0', 'n')(IV)} || ((!({pfrm} ? {p_ub}.v_bool : false)) || (({pfrm} ? {p_vb}.v_int : 0) >= 0))))")
    callee = method("f_use", QS, [("p", "amt_0")], ro(QS), ["0 <= n", pcl], [], [])
    inits = [[(U, "bool", "true"), (V, "int", "3")], [(U, "bool", "false"), (V, "int", "-5")], [(U, "bool", "true"), (V, "int", "-1" if bad else "0")]]
    call = caller("f_call", "f_use(v, 3, 1/2)", QS, "alloc_arr_QS", 3, inits, cl)
    emit(name, expect, note, alloc("alloc_arr_QS", QS) + callee + call)


call_path("path_call_both", "verified", "(2) the caller's PRE row, sets {used} {v} (one per choice of a leaf)", "both", False)
call_path("path_call_vonly", "verified", "(2) the PRE row with only .v's set", "v", False)
call_path("path_call_uonly", "verified", "(2) the PRE row with only .used's set", "u", False)
call_path("path_call_both_fail", "errors 1", "(2) twin: the third element is used with v = -1", "both", True)
call_path("path_call_vonly_fail", "errors 1", "(2) twin, only .v's set", "v", True)


# =============================================================== (3) item 5: one ghost for two leaves; the scalar tie's slot
def two_leaves(name, expect, note, shared, div_leaf):
    """requires(forall p[i].x >= 1)  requires(100 / p[0].<div_leaf> >= 0)"""
    m = "f_gh__0"
    gx, gy = gname(m, "p", (0,), "pre"), gname(m, "p", (1,), "pre")
    if shared:
        gy = gx
    g = guard_lt("0", "n")(IV)
    cl = f"(forall q0: Int :: {{ {gx}(q0) }} {RNG} ==> ({g} || ({gx}(q0) >= 1)))"
    pre = WF_PRE(["p"])
    ghosts = [(gx, "int")] if shared else [(gx, "int"), (gy, "int")]
    sc = [("hv_x_pre", "int"), ("hv_y_pre", "int")]
    ties = [(gx, "p", "0", "hv_x_pre"), (gy, "p", "0", "hv_y_pre")]
    div = {"x": "hv_x_pre != 0", "y": "hv_y_pre != 0"}[div_leaf]
    r = [asst("W x", pre, f"forall q0: Int :: {{ {gx}(q0) }} ({RNG} && (!{g})) ==> {wf_frame('p', 'q0')}"),
         asst("P0", AND(pre, "(n >= 1)"), f"({off('p')} < {off('p')} + n)"),
         asst("DIV", AND(pre, "(n >= 1)", cl), div)]
    dom = domain(f"Hvq_{m}", [f"{gg}(s: Int): Int" for gg, _ in ghosts])
    emit(name, expect, note, dom + wf_head(f"{m}__wf", ["p"], ghosts, sc, ties) + r + ["}", ""])


two_leaves("ghost2_own", "verified", "(3) two ghosts: the divisor p[0].x is nonzero by the clause over x", False, "x")
two_leaves("ghost2_other_fail", "errors 1", "(3) two ghosts: the divisor p[0].y may be 0: the clause says nothing about y", False, "y")
two_leaves("ghost1_shared_evidence", "verified", "(3) NOT A TWIN: one ghost for x and y (planted on purpose) lets the wrong contract verify", True, "y")


def slot_tie(name, expect, note, tie_k, read_k):
    """requires(n >= 2)  requires(forall i == 0 ==> p[i].x >= 1)  requires(100 / p[read_k].x >= 0); the scalar ghost is tied at slot off + tie_k"""
    m = "f_slot__0"
    gx = gname(m, "p", (0,), "pre")
    g = guard_lt("0", "n")(IV)
    body = f"({cmpi('!' + cmpi(IV + ' == 0'))} || ({gx}(q0) >= 1))"
    cl = f"(forall q0: Int :: {{ {gx}(q0) }} {RNG} ==> ({g} || {body}))"
    pre = WF_PRE(["p"])
    r = [asst("W x", pre, f"forall q0: Int :: {{ {gx}(q0) }} ({RNG} && (!{g})) ==> {wf_frame('p', 'q0')}"),
         asst(f"P{read_k}", AND(pre, "(n >= 2)"), f"({off('p')} + {read_k} < {off('p')} + n)"),
         asst("DIV", AND(pre, "(n >= 2)", cl), "hv_x_pre != 0")]
    dom = domain(f"Hvq_{m}", [f"{gx}(s: Int): Int"])
    emit(name, expect, note, dom + wf_head(f"{m}__wf", ["p"], [(gx, "int")], [("hv_x_pre", "int")], [(gx, "p", str(tie_k), "hv_x_pre")]) + r + ["}", ""])


slot_tie("slot0_right", "verified", "(3) item 5 (b): p[0].x tied at slot off + 0: the divisor is nonzero", 0, 0)
slot_tie("slot1_right_fail", "errors 1", "(3) item 5 (b) slot twin: p[1].x tied at its own slot off + 1: the clause about p[0].x does not give it", 1, 1)
slot_tie("slot1_wrong_evidence", "verified", "(3) NOT A TWIN: p[1].x tied at p[0].x's slot (planted on purpose) verifies", 0, 1)
