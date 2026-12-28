#!/usr/bin/env python3
"""Spike S50 of M4.5e3's planning (2026-12-26): hand-built Viper in the shape the lowering would write.

Base: tests/viper-smoke/memory/s48_j_fill.vpr (its prelude and row spellings).  Each fixture is one file
<out>/<name>.vpr whose first line is `// expect: verified` or `// expect: errors N` (the number of errors
Silicon must print).  No inhale, no assume.
"""
import os
import sys

REPO = "/home/matt/Documents/cerastes/cerastes"
OUT = sys.argv[1]

# ---- the prelude: fields and the Block domain of S48 (j), with the globals' block functions added ----
src = open(f"{REPO}/tests/viper-smoke/memory/s48_j_fill.vpr").read().split("\n")
a = next(i for i, l in enumerate(src) if l.startswith("field v_int"))
b = next(i for i, l in enumerate(src) if l == "}" and i > a)
PRELUDE = src[a : b + 1]
k = next(i for i, l in enumerate(PRELUDE) if "function lvloc" in l)
PRELUDE = PRELUDE[: k + 1] + ["  unique function GB_g__0(): Block", "  unique function GB_gp__1(): Block"] + PRELUDE[k + 1 :]
PRELUDE = "\n".join(PRELUDE)

INT_LO, INT_HI = "(-2147483648)", "2147483647"


def leaf(p, k, j):
    """the receiver of member j of element slot k of p's block"""
    return f"loc(member(loc(block_of({p}), {k}), {j}), 0)"


def rng(p, k, n):
    return f"((offset_of({p}) <= {k}) && ({k} < (offset_of({p}) + {n})))"


def range_atoms(kw, p, n, leaves=(0, 1), init=True, amt=None):
    """owns_range(p, n) over struct P { int x; int y; }: the rows per leaf path"""
    a = f", {amt}" if amt else ""
    r = [
        f"{kw} forall k: Int :: {{ loc(block_of({p}), k) }} {rng(p, 'k', n)} ==> ("
        + " && ".join(f"(len(member(loc(block_of({p}), k), {j})) == 1)" for j in leaves)
        + ")"
    ]
    for j in leaves:
        t = leaf(p, "k", j)
        r.append(f"{kw} forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> acc({t}.v_int{a})")
        r.append(f"{kw} forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> acc({t}.d_int{a})")
        if init:
            r.append(f"{kw} forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> {t}.d_int")
            r.append(
                f"{kw} forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> ({t}.d_int ==> (({INT_LO} <= {t}.v_int) && ({t}.v_int <= {INT_HI})))"
            )
    return r


def shape(kw, p, n):
    return [
        f"{kw} {p} != null",
        f"{kw} ({p} == loc(block_of({p}), offset_of({p}))) && (0 <= offset_of({p})) && (offset_of({p}) <= len(block_of({p})))",
        f"{kw} 0 <= {n}",
        f"{kw} (offset_of({p}) + {n}) <= len(block_of({p}))",
    ]


def idx(p):
    return f"(q0 - offset_of({p}))"


def tyr(p):
    return f"(({INT_LO} <= {idx(p)}) && ({idx(p)} <= {INT_HI}))"


def frm(p, site, n):
    """the element slot q0 of p's block lies in the range atom of `site` (no parent_of: the binder is the slot)"""
    e = f"loc(block_of({p}), q0)"
    return f"((block_of({e}) == block_of({site})) && (offset_of({site}) <= offset_of({e})) && (offset_of({e}) < offset_of({site}) + {n}))"


def rd(p, j, site, n):
    return f"({frm(p, site, n)} ? {leaf(p, 'q0', j)}.v_int : 0)"


def guard(p, hi):
    return f"((0 <= {idx(p)}) && ({idx(p)} < {hi}))"


def uq(p, trig, body, extra=""):
    """a user quantifier over one binder; trig is a list of trigger sets"""
    ts = " ".join("{ " + t + " }" for t in trig)
    return f"forall q0: Int :: {ts} ({tyr(p)}{extra}) ==> ({body})"


def method_fill_caller(name, callee, n, xval, yval, pre, extra_after=""):
    """a caller: a local array of n struct P, every leaf written, the PRE row, the call"""
    out = [f"method {name}()", "{", "  var v: Ref", "  var tw: Ref", "  var kq: Perm", f"  v := alloc_arr_P({n})"]
    for i in range(n):
        for j, val in ((0, xval(i)), (1, yval(i))):
            out += [f"  tw := {leaf('v', i, j)}", f"  tw.v_int := {val}", "  tw.d_int := true"]
    out += [f"  assert {pre} //PRE", f"  {callee}(v, {n}, 1/2)"]
    out += [extra_after] if extra_after else []
    out += ["}"]
    return out


ALLOC = """method alloc_arr_P(n: Int) returns (r: Ref)
  requires 1 <= n
  ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)
  ensures forall k: Int :: { loc(block_of(r), k) } (((0 <= k) && (k < n))) ==> ((len(member(loc(block_of(r), k), 0)) == 1) && (len(member(loc(block_of(r), k), 1)) == 1))
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 0), 0) } (((0 <= k) && (k < n))) ==> acc(loc(member(loc(block_of(r), k), 0), 0).v_int)
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 0), 0) } (((0 <= k) && (k < n))) ==> acc(loc(member(loc(block_of(r), k), 0), 0).d_int)
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 0), 0) } (((0 <= k) && (k < n))) ==> (!loc(member(loc(block_of(r), k), 0), 0).d_int)
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 1), 0) } (((0 <= k) && (k < n))) ==> acc(loc(member(loc(block_of(r), k), 1), 0).v_int)
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 1), 0) } (((0 <= k) && (k < n))) ==> acc(loc(member(loc(block_of(r), k), 1), 0).d_int)
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 1), 0) } (((0 <= k) && (k < n))) ==> (!loc(member(loc(block_of(r), k), 1), 0).d_int)
  ensures (lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)
  decreases _

method alloc_struct_0_SA() returns (r: Ref)
  ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == 1)
  ensures (((len(member(r, 0)) == 1) && acc(loc(member(r, 0), 0).v_int)) && acc(loc(member(r, 0), 0).d_int)) && (!loc(member(r, 0), 0).d_int)
  ensures len(member(r, 1)) == 4
  ensures forall j: Int :: { loc(member(r, 1), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(r, 1), j).v_int)
  ensures forall j: Int :: { loc(member(r, 1), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(r, 1), j).d_int)
  ensures forall j: Int :: { loc(member(r, 1), j) } ((0 <= j) && (j < 4)) ==> (!loc(member(r, 1), j).d_int)
  ensures (lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)
  decreases _
"""


def emit(name, expect, comment, body):
    with open(os.path.join(OUT, name + ".vpr"), "w") as f:
        f.write(f"// expect: {expect}\n// S50 {comment}\n")
        f.write("// (hand-built spike fixture of M4.5e3's planning; not emitted by the tool, not linted; no inhale or assume)\n")
        f.write(PRELUDE + "\n\n" + ALLOC + "\n")
        f.write("\n".join(body) + "\n")


def contract_head(name, p="p", n="n", ret=""):
    h = [f"method {name}({p}: Ref, {n}: Int, amt_0: Perm){ret}", "  requires none < amt_0 && amt_0 < write"]
    h += shape("  requires", p, n) + range_atoms("  requires", p, n)
    h += [f"  requires acc(lvloc(block_of({p})).lv, amt_0)", f"  requires ({INT_LO} <= {n}) && ({n} <= {INT_HI})"]
    return h


def contract_tail(p="p", n="n"):
    t = shape("  ensures", p, n) + range_atoms("  ensures", p, n)
    t += [f"  ensures acc(lvloc(block_of({p})).lv, amt_0)"]
    return t


LX, LY = leaf("p", "q0", 0), leaf("p", "q0", 1)
RX, RY = rd("p", 0, "p", "n"), rd("p", 1, "p", "n")


# =====================================================================================================
# (a) two members of one element under one quantifier
# =====================================================================================================
def part_a(trigs, name, expect, comment):
    """trigs: the trigger sets of every two-leaf clause.  Each method USES the fact where only ONE leaf's term stands."""
    body = []
    # --- f_ord: 0 <= p[i].x && p[i].x <= p[i].y; the body reads p[2].x only
    ord_c = uq("p", trigs, f"!{guard('p', 'n')} || ((0 <= {RX}) && ({RX} <= {RY}))")
    body += contract_head("f_ord", ret=" returns (res: Int)") + ["  requires 2 < n", f"  requires {ord_c}"]
    body += contract_tail() + ["  ensures 0 <= res"]
    body += ["{", "  var t: Ref", f"  t := {leaf('p', 'offset_of(p) + 2', 0)}", "  res := t.v_int", "}", ""]
    # --- f_ordy: the same fact used through the y leaf only: 0 <= p[2].y
    body += contract_head("f_ordy", ret=" returns (res: Int)") + ["  requires 2 < n", f"  requires {ord_c}"]
    body += contract_tail() + ["  ensures 0 <= res"]
    body += ["{", "  var t: Ref", f"  t := {leaf('p', 'offset_of(p) + 2', 1)}", "  res := t.v_int", "}", ""]
    # --- f_used: !p[i].x || p[i].y >= 0 (a guard that reads memory); the body reads both leaves of p[1]
    used_c = uq("p", trigs, f"!{guard('p', 'n')} || (!({RX} != 0) || ({RY} >= 0))")
    body += contract_head("f_used", ret=" returns (res: Int)") + ["  requires 1 < n", f"  requires {used_c}"]
    body += contract_tail() + ["  ensures 0 <= res"]
    body += ["{", "  var t: Ref", "  var u: Ref", f"  t := {leaf('p', 'offset_of(p) + 1', 0)}", f"  u := {leaf('p', 'offset_of(p) + 1', 1)}"]
    body += ["  res := 0", "  if (t.v_int != 0) {", "    res := u.v_int", "  }", "}", ""]
    # --- f_sum: 0 <= p[i].x && 0 <= p[i].y && p[i].x + p[i].y <= 10 (arithmetic over two leaves); the body adds p[0]'s
    sum_c = uq("p", trigs, f"!{guard('p', 'n')} || (((0 <= {RX}) && (0 <= {RY})) && (({RX} + {RY}) <= 10))")
    body += contract_head("f_sum", ret=" returns (res: Int)") + ["  requires 0 < n", f"  requires {sum_c}"]
    body += contract_tail() + ["  ensures res <= 10"]
    body += ["{", "  var t: Ref", "  var u: Ref", f"  t := {leaf('p', 'offset_of(p) + 0', 0)}", f"  u := {leaf('p', 'offset_of(p) + 0', 1)}"]
    body += ["  res := t.v_int + u.v_int", "}", ""]
    # --- a caller of f_ord: three elements written, the PRE row over the bound local v
    vx, vy = rd("v", 0, "v", "3"), rd("v", 1, "v", "3")
    vt = [t.replace("block_of(p)", "block_of(v)") for t in trigs]
    pre = uq("v", vt, f"!{guard('v', '3')} || ((0 <= {vx}) && ({vx} <= {vy}))")
    c = method_fill_caller("f_use", "res := f_ord", 3, lambda i: i, lambda i: i + 1, pre)
    c.insert(2, "  var res: Int")
    body += c
    emit(name, expect, comment, body)


part_a(
    [LX, LY],
    "a1_one_binder_set_per_leaf",
    "verified",
    "(a): two members of one element, ONE binder (the element's slot), one trigger set PER LEAF: f_ord and f_ordy use the fact through one leaf's term only, f_used has a guard that reads memory, f_sum arithmetic over the two leaves, f_use a caller with the PRE row",
)
part_a(
    [f"{LX}, {LY}"],
    "a1m_one_set_both_leaves",
    "errors 2",
    "(a), contrast: the same with ONE trigger set holding both leaves' terms (record 0061 item 6's multi-class form): f_ord and f_ordy, where only one leaf's term stands, are expected to FAIL (the listed limit of question 253 would reach every two-member fact)",
)

# ---- (a) f__wf, variant M: one ghost per (root, leaf path, state) ----
A = "((p != null) && ((p == loc(block_of(p), offset_of(p))) && (0 <= offset_of(p)) && (offset_of(p) <= len(block_of(p)))) && (0 <= n) && (offset_of(p) + n <= len(block_of(p))))"
WFHEAD = [
    "  requires none < amt_0 && amt_0 < write",
    "  requires (p == null) || (((p == loc(block_of(p), offset_of(p))) && (0 <= offset_of(p))) && (offset_of(p) <= len(block_of(p))))",
    f"  requires ({INT_LO} <= n) && (n <= {INT_HI})",
]


def gfact_a(g):
    return f"  requires forall s: Int :: {{ {g}(s) }} ({INT_LO} <= {g}(s)) && ({g}(s) <= {INT_HI})"


WFRAME = "((block_of(loc(block_of(p), q0)) == block_of(p)) && (offset_of(p) <= offset_of(loc(block_of(p), q0))) && (offset_of(loc(block_of(p), q0)) < offset_of(p) + n))"


def wf_ok():
    gx, gy = "hvq_f_ord__p_m0_pre", "hvq_f_ord__p_m1_pre"
    q = f"(forall q0: Int :: {{ {gx}(q0) }} {{ {gy}(q0) }} {tyr('p')} ==> (!{guard('p', 'n')} || (((0 <= {gx}(q0)) && ({gx}(q0) <= {gy}(q0))) && ({gy}(q0) <= 100))))"
    b = ["// cerastes:domain-ok 0061", "domain Hvq_f_ord {", f"  function {gx}(s: Int): Int", f"  function {gy}(s: Int): Int", "  function hv_e1_pre(): Int", "  function hv_e2_pre(): Int", "}"]
    b += ["// requires(owns_range(p, n) && forall i: 0 <= p[i].x <= p[i].y <= 100) requires(0 < n) requires(p[0].x + p[0].y <= 200)"]
    b += ["method f_ord__wf(p: Ref, n: Int, amt_0: Perm)"] + WFHEAD + [gfact_a(gx), gfact_a(gy)]
    b += [f"  requires ({INT_LO} <= hv_e1_pre()) && (hv_e1_pre() <= {INT_HI})", f"  requires ({INT_LO} <= hv_e2_pre()) && (hv_e2_pre() <= {INT_HI})"]
    b += [f"  requires hv_e1_pre() == {gx}(offset_of(p) + 0)", f"  requires hv_e2_pre() == {gy}(offset_of(p) + 0)"]
    b += ["{"]
    b += [f"  assert {A} ==> (forall q0: Int :: {{ {gx}(q0) }} ({tyr('p')} && {guard('p', 'n')}) ==> {WFRAME}) //W x"]
    b += [f"  assert {A} ==> (forall q0: Int :: {{ {gy}(q0) }} ({tyr('p')} && {guard('p', 'n')}) ==> {WFRAME}) //W y"]
    b += [f"  assert (({A} && {q}) && (0 < n)) ==> ((offset_of(p) <= offset_of(p) + 0) && (offset_of(p) + 0 < offset_of(p) + n)) //W p[0]"]
    b += [f"  assert (({A} && {q}) && (0 < n)) ==> (!(((hv_e1_pre() + hv_e2_pre()) < {INT_LO}) || ({INT_HI} < (hv_e1_pre() + hv_e2_pre())))) //OVERFLOW"]
    b += ["}"]
    emit("a2_wf_per_leaf", "verified", "(a), f__wf in variant M: one ghost per (root, leaf path, state), type-range fact (a) per ghost, tie (b) per leaf; the overflow row of p[0].x + p[0].y holds only through the two-leaf clause over both ghosts", b)


def wf_div(shared):
    gx = "hvq_f_d__p_pre" if shared else "hvq_f_d__p_m0_pre"
    gy = "hvq_f_d__p_pre" if shared else "hvq_f_d__p_m1_pre"
    q = f"(forall q0: Int :: {{ {gx}(q0) }} {tyr('p')} ==> (!{guard('p', 'n')} || ({gx}(q0) > 0)))"
    fs = [f"  function {gx}(s: Int): Int"] + ([] if shared else [f"  function {gy}(s: Int): Int"])
    b = ["// cerastes:domain-ok 0061", "domain Hvq_f_d {"] + fs + ["  function hv_e1_pre(): Int", "}"]
    b += ["// requires(owns_range(p, n) && forall i: p[i].x > 0) requires(0 < n) requires(100 / p[0].y > 0): WRONG, p[0].y may be 0"]
    b += ["method f_d__wf(p: Ref, n: Int, amt_0: Perm)"] + WFHEAD + [gfact_a(gx)] + ([] if shared else [gfact_a(gy)])
    b += [f"  requires ({INT_LO} <= hv_e1_pre()) && (hv_e1_pre() <= {INT_HI})", f"  requires hv_e1_pre() == {gy}(offset_of(p) + 0)"]
    b += ["{"]
    b += [f"  assert {A} ==> (forall q0: Int :: {{ {gx}(q0) }} ({tyr('p')} && {guard('p', 'n')}) ==> {WFRAME}) //W x"]
    b += [f"  assert (({A} && {q}) && (0 < n)) ==> (hv_e1_pre() != 0) //DIVISION"]
    b += ["}"]
    if shared:
        emit("a2_wf_shared_unsound_evidence", "verified", "(a), EVIDENCE of trap 1, never a form to emit: ONE ghost for the leaves x and y of p; the wrong contract's division row verifies", b)
    else:
        emit("a2_wf_per_leaf_wrong_fail", "errors 1", "(a): the same wrong contract with one ghost per leaf: the division row fails", b)


wf_ok()
wf_div(True)
wf_div(False)


# =====================================================================================================
# (b) loop invariants and checks over members
# =====================================================================================================
def loop_places(p, n, kept=()):
    r = ["    invariant acc(lvloc(block_of(p)).lv, kl_0)"]
    for j in (0, 1):
        t = leaf(p, "k", j)
        r.append(f"    invariant forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> acc({t}.v_int)")
        r.append(f"    invariant forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> acc({t}.d_int)")
        r.append(f"    invariant forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> (old[lh_0]({t}.d_int) ==> {t}.d_int)")
        r.append(f"    invariant forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> ({t}.d_int ==> (({INT_LO} <= {t}.v_int) && ({t}.v_int <= {INT_HI})))")
        if j in kept:
            r.append(f"    invariant forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> ({t}.v_int == old[lh_0]({t}.v_int))")
    return r


def marked(p, n, ind):
    r = []
    for j in (0, 1):
        t = leaf(p, "k", j)
        r.append(f"{ind}assert forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> acc({t}.v_int) //MARKED")
        r.append(f"{ind}assert forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==> acc({t}.d_int) //MARKED")
    return r


def store(j, val):
    return [
        f"    tw := {leaf('p', 'offset_of(p) + v_i', j)}",
        "    assert !((perm(tw.v_int) != write) || (perm(tw.d_int) != write)) //WPERM",
        f"    tw.v_int := {val}",
        "    tw.d_int := true",
    ]


def loop_two(name, expect, comment, yval):
    """for (i = 0; i < n; i++) { p[i].x = 0; p[i].y = yval; } with the invariant forall k < i: p[k].x <= p[k].y"""
    ens = uq("p", [LX, LY], f"!{guard('p', 'n')} || ({RX} <= {RY})")
    inv = uq("p", [LX, LY], f"!{guard('p', 'v_i')} || ({RX} <= {RY})")
    fr = lambda t: f"forall q0: Int :: {{ {t} }} ({tyr('p')} && {guard('p', 'v_i')}) ==> {frm('p', 'p', 'n')}"
    fl = lambda t: f"forall q0: Int :: {{ {t} }} ({tyr('p')} && {guard('p', 'v_i')}) ==> {t}.d_int"
    b = contract_head("f_mk") + contract_tail() + [f"  ensures {ens}"]
    b += ["{", "  var v_i: Int", "  var tw: Ref", "  var kl_0: Perm", "  v_i := 0"] + marked("p", "n", "  ")
    b += ["  kl_0 := perm(lvloc(block_of(p)).lv)", f"  assert {fr(LX)} //FRAME x", f"  assert {fr(LY)} //FRAME y", "  label lh_0", "  while (v_i < n)"]
    b += loop_places("p", "n") + ["    invariant (0 <= v_i) && (v_i <= n)"]
    b += [f"    invariant {fl(LX)}", f"    invariant {fl(LY)}", f"    invariant {inv}", "  {"]
    b += ["    assert !((offset_of(p) + v_i < 0) || (len(block_of(p)) <= offset_of(p) + v_i)) //BOUND"]
    b += store(0, "0") + store(1, yval) + ["    v_i := v_i + 1"] + marked("p", "n", "    ")
    b += ["    assert !(perm(lvloc(block_of(p)).lv) < kl_0) //LIVE", f"    assert {fr(LX)} //FRAME x", f"    assert {fr(LY)} //FRAME y", "  }", "}"]
    emit(name, expect, comment, b)


loop_two("b1_loop_two_leaves", "verified", "(b): a loop that writes both members, its invariant the two-leaf clause below i: FRAME asserts and FLAG lines per leaf read, the clause with one binder and a trigger set per leaf; the ensures follows", "1")
loop_two("b1_loop_two_leaves_fail", "errors 1", "(b), twin: the body writes y = -1: the clause is not preserved (one error)", "(-1)")


def loop_old(name, expect, comment, write_y):
    """W3: for (...) p[i].x = 1; invariant forall k: p[k].y == cerastes_old(p[k].y); no automatic 'values kept' conjunct for y"""
    oy = f"old({rd('p', 1, 'p', 'n')})"
    ens_y = uq("p", [LY], f"!{guard('p', 'n')} || ({RY} == {oy})")
    ens_x = uq("p", [LX], f"!{guard('p', 'n')} || ({RX} == 1)")
    inv_y = uq("p", [LY], f"!{guard('p', 'n')} || ({RY} == {oy})")
    inv_x = uq("p", [LX], f"!{guard('p', 'v_i')} || ({RX} == 1)")
    fr = lambda t, hi: f"forall q0: Int :: {{ {t} }} ({tyr('p')} && {guard('p', hi)}) ==> {frm('p', 'p', 'n')}"
    fl = lambda t, hi: f"forall q0: Int :: {{ {t} }} ({tyr('p')} && {guard('p', hi)}) ==> {t}.d_int"
    b = contract_head("f_fillx") + contract_tail() + [f"  ensures {ens_x}", f"  ensures {ens_y}"]
    b += ["{", "  var v_i: Int", "  var tw: Ref", "  var kl_0: Perm", "  v_i := 0"] + marked("p", "n", "  ")
    b += ["  kl_0 := perm(lvloc(block_of(p)).lv)", f"  assert {fr(LX, 'v_i')} //FRAME x", f"  assert {fr(LY, 'n')} //FRAME y", f"  assert {fr(LY, 'n')} //OLDFRAME y (the entry read against the requires)"]
    b += ["  label lh_0", "  while (v_i < n)"]
    b += loop_places("p", "n") + ["    invariant (0 <= v_i) && (v_i <= n)"]
    b += [f"    invariant {fl(LX, 'v_i')}", f"    invariant {inv_x}", f"    invariant {fl(LY, 'n')}", f"    invariant {inv_y}", "  {"]
    b += ["    assert !((offset_of(p) + v_i < 0) || (len(block_of(p)) <= offset_of(p) + v_i)) //BOUND"]
    b += store(0, "1") + (store(1, "7") if write_y else []) + ["    v_i := v_i + 1"] + marked("p", "n", "    ")
    b += ["    assert !(perm(lvloc(block_of(p)).lv) < kl_0) //LIVE", f"    assert {fr(LX, 'v_i')} //FRAME x", f"    assert {fr(LY, 'n')} //FRAME y", "  }", "}"]
    emit(name, expect, comment, b)


loop_old("b3_loop_old_leaf", "verified", "(b), addition 2 of question 1951: a loop that writes .x, its invariant says every p[k].y is its entry value (Viper's unlabeled old of the framed read); NO automatic values-kept conjunct for y; both ensures follow", False)
loop_old("b3_loop_old_leaf_fail", "errors 1", "(b), twin: the body also writes .y = 7: the old-clause is not preserved", True)


def check_local(name, expect, comment, hi, yval):
    """struct P v[3] written, then CERASTES_CHECK(forall k < hi: v[k].x <= v[k].y): item 10's rows per leaf"""
    VX, VY = leaf("v", "q0", 0), leaf("v", "q0", 1)
    reach = f"({tyr('v')} && {guard('v', hi)})"
    b = ["method f_chk()", "{", "  var v: Ref", "  var tw: Ref", "  v := alloc_arr_P(3)"]
    for i in range(3):
        for j, val in ((0, str(i)), (1, yval(i))):
            b += [f"  tw := {leaf('v', i, j)}", f"  tw.v_int := {val}", "  tw.d_int := true"]
    for t in (VX, VY):
        b += [f"  assert forall q0: Int :: {{ {t} }} {reach} ==> ((0 <= q0) && (q0 < 3)) //BOUND"]
        b += [f"  assert forall q0: Int :: {{ {t} }} {reach} ==> acc({t}.v_int, wildcard) //MARKED v"]
        b += [f"  assert forall q0: Int :: {{ {t} }} {reach} ==> acc({t}.d_int, wildcard) //MARKED d"]
        b += [f"  assert forall q0: Int :: {{ {t} }} {reach} ==> {t}.d_int //FLAG"]
    b += [f"  assert forall q0: Int :: {{ {VX} }} {{ {VY} }} {tyr('v')} ==> (!{guard('v', hi)} || ({VX}.v_int <= {VY}.v_int)) //CHECK"]
    b += ["}"]
    emit(name, expect, comment, b)


check_local("b2_check_local_array", "verified", "(b): a check over a local array of structures: per leaf the bound row, the marked rows of v_int and d_int with wildcard under the quantifier, the flag row; then the two-leaf fact", "3", lambda i: str(i + 1))
check_local("b2_check_local_array_value_fail", "errors 1", "(b), twin: v[1].y is 0 < v[1].x: the fact fails", "3", lambda i: "0" if i == 1 else str(i + 1))
check_local("b2_check_local_array_bound_fail", "errors 2", "(b), twin: the quantifier reaches k == 3, past the array: the bound row of each leaf fails (a failed row is assumed afterwards)", "4", lambda i: str(i + 1))


# =====================================================================================================
# (c) a member array as the argument; the count read from memory (addition 1 of question 1951)
# =====================================================================================================
def member_code(name, expect, comment, bound_local, hi):
    """struct SA { int n; int a[4]; } s written; CHECK(forall(pos, s.a, hi)); then a loop with the same clause as invariant"""
    blk = "block_of(t)" if bound_local else "member(v_s, 1)"
    e = f"loc({blk}, q0)"
    ty = f"(({INT_LO} <= q0) && (q0 <= {INT_HI}))"
    reach = f"({ty} && ((0 <= q0) && (q0 < {hi})))"
    b = ["method f_s()", "{", "  var v_s: Ref", "  var t: Ref", "  var tw: Ref", "  var v_i: Int", "  var kl_0: Perm", "  v_s := alloc_struct_0_SA()"]
    b += ["  tw := loc(member(v_s, 0), 0)", "  tw.v_int := 4", "  tw.d_int := true"]
    for i in range(4):
        b += [f"  tw := loc(member(v_s, 1), {i})", f"  tw.v_int := {i + 1}", "  tw.d_int := true"]
    b += ["  t := loc(member(v_s, 1), 0)"]
    b += [f"  assert forall q0: Int :: {{ {e} }} {reach} ==> ((0 <= q0) && (q0 < 4)) //BOUND"]
    b += [f"  assert forall q0: Int :: {{ {e} }} {reach} ==> acc({e}.v_int, wildcard) //MARKED v", f"  assert forall q0: Int :: {{ {e} }} {reach} ==> acc({e}.d_int, wildcard) //MARKED d"]
    b += [f"  assert forall q0: Int :: {{ {e} }} {reach} ==> {e}.d_int //FLAG"]
    b += [f"  assert forall q0: Int :: {{ {e} }} {ty} ==> (!((0 <= q0) && (q0 < {hi})) || ({e}.v_int > 0)) //CHECK"]
    # the loop of forall_reject_member_array_code.c's f_f03: the array part is a place of the loop
    inr = f"((0 <= q0) && (q0 < 4))"
    b += ["  v_i := 0", "  kl_0 := perm(lvloc(block_of(v_s)).lv)"]
    b += [f"  assert forall q0: Int :: {{ {e} }} {reach} ==> {inr} //FRAME", "  label lh_0", "  while (v_i < 3)"]
    b += ["    invariant acc(lvloc(block_of(v_s)).lv, kl_0)"]
    b += ["    invariant acc(loc(member(v_s, 0), 0).v_int) && acc(loc(member(v_s, 0), 0).d_int)"]
    b += ["    invariant forall j: Int :: { loc(member(v_s, 1), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(v_s, 1), j).v_int)"]
    b += ["    invariant forall j: Int :: { loc(member(v_s, 1), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(v_s, 1), j).d_int)"]
    b += ["    invariant forall j: Int :: { loc(member(v_s, 1), j) } ((0 <= j) && (j < 4)) ==> (loc(member(v_s, 1), j).v_int == old[lh_0](loc(member(v_s, 1), j).v_int))"]
    b += ["    invariant forall j: Int :: { loc(member(v_s, 1), j) } ((0 <= j) && (j < 4)) ==> (old[lh_0](loc(member(v_s, 1), j).d_int) ==> loc(member(v_s, 1), j).d_int)"]
    if bound_local:
        b += ["    invariant t == loc(member(v_s, 1), 0)"]
    b += ["    invariant (0 <= v_i) && (v_i <= 3)"]
    b += [f"    invariant forall q0: Int :: {{ {e} }} {reach} ==> {inr} //BOUND line"]
    b += [f"    invariant forall q0: Int :: {{ {e} }} ({reach} && {inr}) ==> {e}.d_int //FLAG line"]
    b += [f"    invariant forall q0: Int :: {{ {e} }} {ty} ==> (!((0 <= q0) && (q0 < {hi})) || (({inr} ? {e}.v_int : 0) > 0))", "  {"]
    b += ["    v_i := v_i + 1", f"    assert forall q0: Int :: {{ {e} }} {reach} ==> {inr} //FRAME", "  }"]
    b += ["  tw := loc(member(v_s, 1), 2)", "  assert tw.v_int > 0 //USE after the loop", "}"]
    emit(name, expect, comment, b)


member_code("c1_member_array_code_block_term", "verified", "(c): s.a of a local structure as the argument, in a check and in a loop invariant, trigger over the member's BLOCK TERM loc(member(v_s, 1), q0)", False, "4")
member_code("c1_member_array_code_bound_local", "verified", "(c): the same with the member array bound to a local t (t == loc(member(v_s, 1), 0)), trigger loc(block_of(t), q0); the loop carries the binding as an invariant", True, "4")
member_code("c1_member_array_code_past_fail", "errors 5", "(c), twin: the count is 5, past the array of 4: only bound and frame rows fail (the check's bound; the loop's frame at entry, its bound line at entry and at the back edge, the frame at the back edge); the count of 5 is as observed", False, "5")


def stack():
    """struct St { int top; int items[4]; }: forall(nonneg, s->items, s->top) in contracts, the count read from memory"""
    top = "loc(member(p, 0), 0)"
    e = "loc(member(p, 1), q0)"
    ty = f"(({INT_LO} <= q0) && (q0 <= {INT_HI}))"
    inr = "((block_of(loc(member(p, 1), q0)) == member(p, 1)) && (0 <= offset_of(loc(member(p, 1), q0))) && (offset_of(loc(member(p, 1), q0)) < 4))"
    cl = lambda st: f"forall q0: Int :: {{ {e} }} {ty} ==> (!((0 <= q0) && (q0 < {st})) || (({inr} ? {e}.v_int : 0) >= 0))"

    def owns(kw):
        return [
            f"{kw} p != null",
            f"{kw} (p == loc(block_of(p), offset_of(p))) && (0 <= offset_of(p)) && (offset_of(p) < len(block_of(p)))",
            f"{kw} (len(member(p, 0)) == 1) && (len(member(p, 1)) == 4)",
            f"{kw} acc({top}.v_int) && acc({top}.d_int) && {top}.d_int",
            f"{kw} forall j: Int :: {{ loc(member(p, 1), j) }} ((0 <= j) && (j < 4)) ==> acc(loc(member(p, 1), j).v_int)",
            f"{kw} forall j: Int :: {{ loc(member(p, 1), j) }} ((0 <= j) && (j < 4)) ==> acc(loc(member(p, 1), j).d_int)",
            f"{kw} forall j: Int :: {{ loc(member(p, 1), j) }} ((0 <= j) && (j < 4)) ==> loc(member(p, 1), j).d_int",
            f"{kw} acc(lvloc(block_of(p)).lv, amt_0)",
        ]

    b = ["method f_peek(p: Ref, amt_0: Perm) returns (res: Int)", "  requires none < amt_0 && amt_0 < write"] + owns("  requires")
    b += [f"  requires (0 < {top}.v_int) && ({top}.v_int <= 4)", f"  requires {cl(top + '.v_int')}"] + owns("  ensures") + ["  ensures 0 <= res"]
    b += ["{", "  var tw: Ref", f"  tw := loc(member(p, 1), {top}.v_int - 1)", "  res := tw.v_int", "}", ""]
    b += ["method f_push(p: Ref, v: Int, amt_0: Perm)", "  requires none < amt_0 && amt_0 < write"] + owns("  requires")
    b += [f"  requires (0 <= {top}.v_int) && ({top}.v_int < 4)", "  requires 0 <= v", f"  requires {cl(top + '.v_int')}"] + owns("  ensures")
    b += [f"  ensures {top}.v_int == old({top}.v_int) + 1", f"  ensures {cl(top + '.v_int')}"]
    b += ["{", "  var tw: Ref", f"  tw := loc(member(p, 1), {top}.v_int)", "  tw.v_int := v", "  tw.d_int := true", f"  {top}.v_int := {top}.v_int + 1", "}", ""]
    # a caller: an empty stack, two pushes, a peek
    b += ["method f_use()", "{", "  var s: Ref", "  var r: Int", "  s := alloc_struct_0_SA()", "  loc(member(s, 0), 0).v_int := 0", "  loc(member(s, 0), 0).d_int := true"]
    for i in range(4):
        b += [f"  loc(member(s, 1), {i}).v_int := 0", f"  loc(member(s, 1), {i}).d_int := true"]
    b += ["  f_push(s, 5, 1/2)", "  f_push(s, 6, 1/2)", "  r := f_peek(s, 1/2)", "  assert 0 <= r", "}", ""]
    # f__wf of f_peek, variant M: the count is the scalar ghost of p->top, the elements the ghost of the member place
    g = "hvq_f_peek__p_r1_pre"
    Ap = "((p != null) && ((p == loc(block_of(p), offset_of(p))) && (0 <= offset_of(p)) && (offset_of(p) < len(block_of(p)))))"
    b += ["// cerastes:domain-ok 0061", "domain Hvq_f_peek {", f"  function {g}(s: Int): Int", "  function hv_e1_pre(): Int", "}"]
    b += ["method f_peek__wf(p: Ref, amt_0: Perm)", "  requires none < amt_0 && amt_0 < write", gfact_a(g)]
    b += [f"  requires ({INT_LO} <= hv_e1_pre()) && (hv_e1_pre() <= {INT_HI})", "{"]
    b += [f"  assert ({Ap} && ((0 < hv_e1_pre()) && (hv_e1_pre() <= 4))) ==> (forall q0: Int :: {{ {g}(q0) }} ({ty} && ((0 <= q0) && (q0 < hv_e1_pre()))) ==> ((0 <= q0) && (q0 < 4))) //W items under the count read", "}"]
    emit("c2_member_count_from_memory", "verified", "(c) with addition 1 of question 1951: forall(nonneg, s->items, s->top) under owns(*s): the trigger over the member's block term, the count the framed read of s->top inside the quantifier; push re-establishes it after writing an element and the count; a caller; f__wf with the count as a scalar ghost", b)

    # twin: push without `0 <= v`: its ensures clause must fail
    b2 = [l for l in b if l != "  requires 0 <= v"]
    emit("c2_member_count_from_memory_fail", "errors 1", "(c), twin: push without 0 <= v: its quantified ensures fails (one error, as observed: the caller sees the callee's contract only)", b2)


stack()


# =====================================================================================================
# (d) a global array in a contract
# =====================================================================================================
def glob():
    G = "GB_g__0()"
    e = f"loc({G}, q0)"
    ty = f"(({INT_LO} <= q0) && (q0 <= {INT_HI}))"
    inr = f"((block_of({e}) == {G}) && (0 <= offset_of({e})) && (offset_of({e}) < 4))"
    cl = f"forall q0: Int :: {{ {e} }} {ty} ==> (!((0 <= q0) && (q0 < 4)) || (({inr} ? {e}.v_int : 0) >= 0))"

    def atoms(kw, amt):
        a = f", {amt}" if amt else ""
        return [
            f"{kw} len({G}) == 4",
            f"{kw} forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < 4)) ==> acc(loc({G}, k).v_int{a})",
            f"{kw} forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < 4)) ==> acc(loc({G}, k).d_int{a})",
            f"{kw} forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < 4)) ==> loc({G}, k).d_int",
        ]

    b = ["// int g[4]; int third(void) requires(reads(g) && forall(nonneg, g, 4)) ensures(reads(g) && r >= 0)"]
    b += ["method f_third(amt_g: Perm) returns (res: Int)", "  requires none < amt_g && amt_g < write"] + atoms("  requires", "amt_g") + [f"  requires {cl}"]
    b += atoms("  ensures", "amt_g") + ["  ensures 0 <= res", "{", "  var tw: Ref", f"  tw := loc({G}, 2)", "  res := tw.v_int", "}", ""]
    b += ["method f_main()"] + atoms("  requires", None) + ["{", "  var r: Int"]
    for i in range(4):
        b += [f"  loc({G}, {i}).v_int := {i}"]
    b += [f"  assert {cl} //PRE", "  r := f_third(1/2)", "  assert 0 <= r", f"  loc({G}, 1).v_int := 9 // the whole permission is back", "}", ""]
    g = "hvq_f_third__g_g__0_pre"
    b += ["// cerastes:domain-ok 0061", "domain Hvq_f_third {", f"  function {g}(s: Int): Int", "}"]
    b += ["method f_third__wf(amt_g: Perm)", "  requires none < amt_g && amt_g < write", gfact_a(g), "{"]
    b += [f"  assert forall q0: Int :: {{ {g}(q0) }} ({ty} && ((0 <= q0) && (q0 < 4))) ==> ((0 <= q0) && (q0 < 4)) //W g", "}", ""]

    # ---- struct P gp[3] in a contract, two leaves of one element ----
    GP = "GB_gp__1()"
    ge = f"loc({GP}, q0)"
    gl = lambda j, k="q0": f"loc(member(loc({GP}, {k}), {j}), 0)"
    ginr = f"((block_of({ge}) == {GP}) && (0 <= offset_of({ge})) && (offset_of({ge}) < 3))"
    grd = lambda j: f"({ginr} ? {gl(j)}.v_int : 0)"
    gcl = f"forall q0: Int :: {{ {gl(0)} }} {{ {gl(1)} }} {ty} ==> (!((0 <= q0) && (q0 < 3)) || ({grd(0)} <= {grd(1)}))"

    def gatoms(kw, amt):
        a = f", {amt}" if amt else ""
        r = [f"{kw} len({GP}) == 3", f"{kw} forall k: Int :: {{ loc({GP}, k) }} ((0 <= k) && (k < 3)) ==> ((len(member(loc({GP}, k), 0)) == 1) && (len(member(loc({GP}, k), 1)) == 1))"]
        for j in (0, 1):
            t = gl(j, "k")
            r += [f"{kw} forall k: Int :: {{ {t} }} ((0 <= k) && (k < 3)) ==> acc({t}.v_int{a})", f"{kw} forall k: Int :: {{ {t} }} ((0 <= k) && (k < 3)) ==> acc({t}.d_int{a})"]
            r += [f"{kw} forall k: Int :: {{ {t} }} ((0 <= k) && (k < 3)) ==> {t}.d_int"]
        return r

    b += ["// struct P gp[3]; int gap(void) requires(reads(gp) && forall(ordered, gp, 3)) ensures(reads(gp) && r >= 0): reads gp[1].y - gp[1].x through the y term and the x term"]
    b += ["method f_gap(amt_g: Perm) returns (res: Int)", "  requires none < amt_g && amt_g < write"] + gatoms("  requires", "amt_g") + [f"  requires {gcl}"]
    b += gatoms("  ensures", "amt_g") + ["  ensures 0 <= res", "{", f"  res := {gl(1, 1)}.v_int - {gl(0, 1)}.v_int", "}"]
    emit("d1_global_contract", "verified", "(d): a global array as the argument in a contract under reads(g): the trigger loc(GB_g(), q0), framing against the global's block, a caller that holds the global, f__wf with a ghost rooted at the global; and a global array of structures with two leaves of one element", b)


glob()
print("written:", sorted(os.listdir(OUT)))
