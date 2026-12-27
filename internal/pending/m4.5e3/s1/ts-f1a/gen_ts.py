#!/usr/bin/env python3
"""T-S for F1a (M4.5e3 session 1): hand-built Viper with the rows spelled as the lowering writes them at the base 104d615009 (copied
from the baseline's range_struct_contract, forall_neighbours, forall_unindexed_read, forall_copy_loop and forall_must_init_ensures), by
extending the planning's gen.py.  Usage: gen_ts.py <prelude.vpr> <outdir>.  The prelude (fields and the Block domain) is taken from
<prelude.vpr>; the struct fields this file needs are added to it.  Each fixture's first line is `// expect: verified` or
`// expect: errors N`; each failing row carries a //TAG.  No inhale, no assume.
"""
import itertools
import os
import sys

SRC, OUT = sys.argv[1], sys.argv[2]
src = open(SRC).read().split("\n")
a = next(i for i, l in enumerate(src) if l.startswith("field "))
b = next(i for i, l in enumerate(src) if l == "}" and i > a)
FIELDS = [
    "field v_int: Int", "field d_int: Bool", "field v_bool: Bool", "field d_bool: Bool",
    "field v_ptr_int: Ref", "field d_ptr_int: Bool", "field lv: Bool",
]
dom = next(i for i, l in enumerate(src) if l.startswith("// cerastes:domain-ok") and i >= a)
PRELUDE = "\n".join(FIELDS + [""] + src[dom:b + 1])

LO, HI = "(-2147483648)", "2147483647"
FLD = {"int": ("v_int", "d_int", "Int", "0"), "bool": ("v_bool", "d_bool", "Bool", "false"),
       "ptr": ("v_ptr_int", "d_ptr_int", "Ref", "null")}


def off(p):
    return f"offset_of({p})"


def elem(p, k):
    return f"loc(block_of({p}), {k})"


def leaf(p, k, path):
    t = elem(p, k)
    for j in path:
        t = f"loc(member({t}, {j}), 0)"
    return t


def shape1(p):
    return f"(({p} == loc(block_of({p}), {off(p)})) && (0 <= {off(p)})) && ({off(p)} <= len(block_of({p})))"


def rng(p, k, n):
    return f"(({off(p)} <= {k}) && ({k} < ({off(p)} + {n})))"


class Struct:
    """leaves: list of (path tuple, kind); inner: paths of nested struct members (for the len rows)"""

    def __init__(self, leaves, lens):
        self.leaves = leaves
        self.lens = lens  # list of (path_to_struct, member) -> len(member(<elem path>, member)) == 1

    def lenrow(self, p, k):
        parts = []
        for path, m in self.lens:
            parts.append(f"(len(member({leaf(p, k, path)}, {m})) == 1)")
        return " && ".join(parts)


P = Struct([((0,), "int"), ((1,), "int")], [((), 0), ((), 1)])
T = Struct([((0, 0), "int"), ((0, 1), "int"), ((1,), "int")], [((), 0), ((), 1), ((0,), 0), ((0,), 1)])
Q = Struct([((0,), "bool"), ((1,), "int"), ((2,), "ptr")], [((), 0), ((), 1), ((), 2)])


def atoms(kw, st, p, n, amt=None, init=True):
    """owns_range (amt None) or reads_range over `st`: the rows per leaf path, as the lowering writes them"""
    a = f", {amt}" if amt else ""
    r = [f"  {kw} forall k: Int :: {{ {elem(p, 'k')} }} {rng(p, 'k', n)} ==> ({st.lenrow(p, 'k')})"]
    for path, kind in st.leaves:
        v, d, _, _ = FLD[kind]
        t = leaf(p, "k", path)
        head = f"  {kw} forall k: Int :: {{ {t} }} {rng(p, 'k', n)} ==>"
        r.append(f"{head} acc({t}.{v}{a})")
        r.append(f"{head} acc({t}.{d}{a})")
        if init:
            r.append(f"{head} {t}.{d}")
        if kind == "int":
            r.append(f"{head} ({t}.{d} ==> (({LO} <= {t}.{v}) && ({t}.{v} <= {HI})))")
        if kind == "ptr":
            r.append(f"{head} ({t}.{d} ==> (({t}.{v} == null) || ((({t}.{v} == loc(block_of({t}.{v}), offset_of({t}.{v}))) && (0 <= offset_of({t}.{v}))) && (offset_of({t}.{v}) <= len(block_of({t}.{v}))))))")
    return r


def pshape(kw, p, n):
    return [
        f"  {kw} ({p} == null) || ({shape1(p)})",
        f"  {kw} {p} != null",
        f"  {kw} 0 <= {n}",
        f"  {kw} ({off(p)} + {n}) <= len(block_of({p}))",
    ]


# ------------------------------------------------------------------- clause
class Clause:
    """a user quantifier: classes = list of (param, c, [(path, kind)]); E(vals) builds the body from {(class, path): value term}.
    `guard(i)` is the text of the guard disjunct `!(..)` in the lowering's int encoding."""

    def __init__(self, classes, guard, body):
        self.classes = classes
        self.guard = guard
        self.body = body

    def binders(self):
        return [f"q{j}" for j in range(len(self.classes))]

    def ival(self):
        p, c, _ = self.classes[0]
        d = f"(q0 - {off(p)})"
        return d if c == 0 else f"({d} - {c})"

    def antecedent(self):
        p0, c0, _ = self.classes[0]
        iv = self.ival()
        parts = [f"(({LO} <= {iv}) && ({iv} <= {HI}))"]
        for j, (p, c, _) in enumerate(self.classes[1:], 1):
            s = f"({off(p)} + {iv})"
            if c:
                s = f"({s} + {c})"
            parts.append(f"(q{j} == {s})")
        e = parts[0]
        for x in parts[1:]:
            e = f"({e} && {x})"
        return e

    def decl(self):
        return ", ".join(f"{q}: Int" for q in self.binders())

    def method_value(self, j, path, kind, n):
        p, _, _ = self.classes[j]
        q = f"q{j}"
        v, _, _, zero = FLD[kind]
        frm = f"(((block_of({elem(p, q)}) == block_of({p})) && ({off(p)} <= offset_of({elem(p, q)}))) && (offset_of({elem(p, q)}) < ({off(p)} + {n})))"
        return f"({frm} ? {leaf(p, q, path)}.{v} : {zero})"

    def method_triggers(self):
        choices = [[leaf(self.classes[j][0], f"q{j}", path) for path, _ in self.classes[j][2]] for j in range(len(self.classes))]
        return " ".join("{ " + ", ".join(c) + " }" for c in itertools.product(*choices))

    def method_text(self, n):
        vals = {(j, path): self.method_value(j, path, kind, n) for j, (p, c, ls) in enumerate(self.classes) for path, kind in ls}
        g = self.guard(self.ival())
        return f"(forall {self.decl()} :: {self.method_triggers()} {self.antecedent()} ==> ({g} || ({self.body(vals)})))"

    def wf_text(self, ghost):
        """ghost(j, path) -> the ghost function name of class j's leaf"""
        choices = [[f"{ghost(j, path)}(q{j})" for path, _ in self.classes[j][2]] for j in range(len(self.classes))]
        trig = " ".join("{ " + ", ".join(c) + " }" for c in itertools.product(*choices))
        vals = {(j, path): f"{ghost(j, path)}(q{j})" for j, (p, c, ls) in enumerate(self.classes) for path, _ in ls}
        g = self.guard(self.ival())
        return f"(forall {self.decl()} :: {trig} {self.antecedent()} ==> ({g} || ({self.body(vals)})))"


def cmpi(c):
    return f"((({c}) ? 1 : 0) != 0)"


def guard_lt(lo_text, hi):
    """`!(0 <= i && i < hi)` as the lowering writes a C expression"""
    def g(iv):
        return cmpi(f"!{cmpi(cmpi(lo_text + ' <= ' + iv) + ' && ' + cmpi(iv + ' < ' + hi))}")
    return g


def AND(*xs):
    e = xs[0]
    for x in xs[1:]:
        e = f"({e} && {x})"
    return e


def ge(a, b):
    return f"({a} >= {b})"


def le(a, b):
    return f"({a} <= {b})"


def eq(a, b):
    return f"({a} == {b})"


# ------------------------------------------------------------------- method and wf
def method(name, st, params, pre_atoms, requires, ensures, body, rets="", extra_args=""):
    """params: list of (p, amt) pointer params of struct `st`, all of size n (reads_range with that amount)"""
    args = ", ".join([f"{p}: Ref" for p, _ in params] + ["n: Int"] + [f"{a}: Perm" for _, a in params])
    h = [f"method {name}({args}){rets}", f"  requires ({LO} <= n) && (n <= {HI})"]
    for _, a in params:
        h.append(f"  requires (none < {a}) && ({a} < write)")
    for p, a in params:
        h += pshape("requires", p, "n") + pre_atoms("requires", p, a)
        h.append(f"  requires acc(lvloc(block_of({p})).lv, {a})")
    h += [f"  requires {r}" for r in requires]
    for p, a in params:
        h += pshape("ensures", p, "n") + pre_atoms("ensures", p, a)
        h.append(f"  ensures acc(lvloc(block_of({p})).lv, {a})")
    h += [f"  ensures {e}" for e in ensures]
    return h + ["{"] + body + ["}", ""]


def ro(st):
    return lambda kw, p, a: atoms(kw, st, p, "n", amt=a)


ALLOC = {}


def alloc(name, st):
    out = [f"method {name}(n: Int) returns (r: Ref)", "  requires 1 <= n",
           "  ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)",
           f"  ensures forall k: Int :: {{ loc(block_of(r), k) }} ((0 <= k) && (k < n)) ==> ({st.lenrow('r', 'k')})"]
    for path, kind in st.leaves:
        v, d, _, _ = FLD[kind]
        t = leaf("r", "k", path)
        head = f"  ensures forall k: Int :: {{ {t} }} ((0 <= k) && (k < n)) ==>"
        out += [f"{head} acc({t}.{v})", f"{head} acc({t}.{d})", f"{head} (!{t}.{d})"]
    out += ["  ensures (lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)", "  decreases _", ""]
    return out


def writes(var, path, kind, k, val):
    v, d, _, _ = FLD[kind]
    return [f"  tw := {leaf(var, k, path)}", f"  tw.{v} := {val}", f"  tw.{d} := true"]


WF_PRE1 = lambda p: AND(f"(({p} != null) && (({p} == null) || ({shape1(p)})))", "(0 <= n)", f"(({off(p)} + n) <= len(block_of({p})))")


def WF_PRE(ps):
    return AND(*[WF_PRE1(p) for p in ps])


def wf_frame(p, q):
    e = elem(p, q)
    return f"(((block_of({e}) == block_of({p})) && ({off(p)} <= offset_of({e}))) && (offset_of({e}) < ({off(p)} + n)))"


def emit(name, expect, comment, parts):
    with open(os.path.join(OUT, name + ".vpr"), "w") as f:
        f.write(f"// expect: {expect}\n// T-S F1a {comment}\n")
        f.write("// (hand-built fixture of M4.5e3 session 1; not emitted by the tool, not linted; no inhale or assume)\n")
        f.write(PRELUDE + "\n\n" + "\n".join(parts) + "\n")


def gname(m, p, path, state):
    return f"hvq_{m}__{p}_" + "".join(f"m{j}_" for j in path) + state


def domain(name, fns):
    return ["// cerastes:domain-ok 0061", f"domain {name} {{"] + [f"  function {f}" for f in fns] + ["}", ""]


def gfact_a(g, kind):
    if kind == "int":
        return f"  requires forall s: Int :: {{ {g}(s) }} ({LO} <= {g}(s)) && ({g}(s) <= {HI})"
    if kind == "ptr":
        return f"  requires forall s: Int :: {{ {g}(s) }} ({g}(s) == null) || ((({g}(s) == loc(block_of({g}(s)), offset_of({g}(s)))) && (0 <= offset_of({g}(s)))) && (offset_of({g}(s)) <= len(block_of({g}(s)))))"
    return None  # bool: no range


def wf_head(name, ps, ghosts, scalars, ties, extra=()):
    """ghosts: list of (name, kind); scalars: list of (name, kind); ties: list of (ghost, p, offset-expr, scalar)"""
    args = ", ".join([f"{p}: Ref" for p in ps] + ["n: Int"] + [f"amt_{i}: Perm" for i in range(len(ps))]
                     + [f"{s}: {FLD[k][2]}" for s, k in scalars])
    h = [f"method {name}({args})", "  requires " + AND(*[f"((none < amt_{i}) && (amt_{i} < write))" for i in range(len(ps))])]
    for p in ps:
        h.append(f"  requires ({p} == null) || ({shape1(p)})")
    h.append(f"  requires ({LO} <= n) && (n <= {HI})")
    for s, k in scalars:
        if k == "int":
            h.append(f"  requires ({LO} <= {s}) && ({s} <= {HI})")
    h += [x for g, k in ghosts for x in [gfact_a(g, k)] if x]
    h += [f"  requires {g}({off(p)} + {e}) == {s}" for g, p, e, s in ties]
    h += list(extra)
    return h + ["  decreases", "{"]


def fact_c(g, h, p, q):
    return f"  requires (block_of({p}) == block_of({q})) ==> (forall s: Int :: {{ {g}(s) }} {{ {h}(s) }} {g}(s) == {h}(s))"


def fact_d(post, pre, p):
    return f"  requires forall s: Int :: {{ {post}(s) }} {{ {pre}(s) }} (({off(p)} <= s) && (s < ({off(p)} + n))) ==> ({post}(s) == {pre}(s))"


def caller(name, callee_text, st, alloc_name, count, inits, pre_clause, result=True):
    """inits: list per element of list of (path, kind, value); pre_clause: the clause text over v with count"""
    out = [f"method {name}()", "{", "  var v: Ref", "  var tw: Ref", "  var res: Int", f"  v := {alloc_name}({count})"]
    for i, vals in enumerate(inits):
        for path, kind, val in vals:
            out += writes("v", path, kind, str(i), val)
    out += [f"  assert {pre_clause} //PRE", f"  {callee_text}", "}", ""]
    return out


# ====================================================================================================================
X, Y = ((0,), "int"), ((1,), "int")
PX, PY = X[0], Y[0]


def asst(tag, pre, inner):
    return f"  assert ({pre}) ==> ({inner}) //{tag}"


def frame_rows(m, p, cl, state="pre"):
    """the framing row of every leaf read of clause cl, one per (class, leaf), guard prefix = range and the clause's guard"""
    out = []
    for j, (pp, c, ls) in enumerate(cl.classes):
        for path, _ in ls:
            g = gname(m, pp, path, state)
            q = f"q{j}"
            iv = f"(q{j} - {off(pp)})" if c == 0 else f"((q{j} - {off(pp)}) - {c})"
            ante = f"(({LO} <= {iv}) && ({iv} <= {HI})) && (!{cl.guard(iv)})"
            tag = f"W {pp}[+{c}].{''.join(map(str, path))}"
            out.append(asst(tag, WF_PRE([pp]), f"forall {q}: Int :: {{ {g}({q}) }} ({ante}) ==> {wf_frame(pp, q)}"))
    return out


# ---------------- TS1: two slot classes, one leaf each (p[i].x <= p[i + 1].y): product 1 x 1
def ts1():
    cl = Clause([("p", 0, [X]), ("p", 1, [Y])], guard_lt("0", "(n - 1)"), lambda v: le(v[(0, PX)], v[(1, PY)]))
    head = alloc("alloc_arr_P", P)

    def use(name, k0, l0, k1, l1, ens):
        body = ["  var t: Ref", "  var u: Ref", f"  t := {leaf('p', off('p') + ' + ' + str(k0), l0)}",
                f"  u := {leaf('p', off('p') + ' + ' + str(k1), l1)}", "  res := u.v_int - t.v_int"]
        return method(name, P, [("p", "amt_0")], ro(P), ["1 < n", cl.method_text("n")], [ens], body, rets=" returns (res: Int)")

    ok = use("f_use", 0, PX, 1, PY, "0 <= res")
    call = caller("f_call", "res := f_use(v, 3, 1/2)", P, "alloc_arr_P", 3,
                  [[(PX, "int", 1), (PY, "int", 9)], [(PX, "int", 2), (PY, "int", 3)], [(PX, "int", 0), (PY, "int", 4)]],
                  Clause([("v", 0, [X]), ("v", 1, [Y])], guard_lt("0", "(3 - 1)"), lambda v: le(v[(0, PX)], v[(1, PY)])).method_text("3"))
    emit("ts1_two_classes_1x1", "verified", "(1) two slot classes, one leaf each; a callee uses the fact through its two terms, a caller proves the PRE row", head + ok + call)
    bad = use("f_wrong", 1, PX, 0, PY, "0 <= res")  # claims p[0].y >= p[1].x, the converse pairing
    emit("ts1_two_classes_1x1_fail", "errors 1", "(1) twin: the callee claims the converse pairing p[0].y - p[1].x >= 0, which the clause does not give", head + bad)
    # the PRE row of a wrong caller: the third pair breaks
    badcall = caller("f_call", "res := f_use(v, 3, 1/2)", P, "alloc_arr_P", 3,
                     [[(PX, "int", 1), (PY, "int", 9)], [(PX, "int", 5), (PY, "int", 3)], [(PX, "int", 0), (PY, "int", 4)]],
                     Clause([("v", 0, [X]), ("v", 1, [Y])], guard_lt("0", "(3 - 1)"), lambda v: le(v[(0, PX)], v[(1, PY)])).method_text("3"))
    emit("ts1_two_classes_1x1_caller_fail", "errors 1", "(1) twin: the caller's p[1].x = 5 is above p[2].y = 4: the PRE row fails", head + ok + badcall)


# ---------------- TS2: two leaves on each side (p[i].x <= p[i+1].x && p[i].y <= p[i+1].y): 2 x 2 = 4 sets
def ts2():
    def mk(p):
        return Clause([(p, 0, [X, Y]), (p, 1, [X, Y])], guard_lt("0", "(n - 1)" if p == "p" else "(3 - 1)"),
                      lambda v: AND(le(v[(0, PX)], v[(1, PX)]), le(v[(0, PY)], v[(1, PY)])))
    cl = mk("p")

    def use(name, k0, l0, k1, l1):
        body = ["  var t: Ref", "  var u: Ref", f"  t := {leaf('p', off('p') + ' + ' + str(k0), l0)}",
                f"  u := {leaf('p', off('p') + ' + ' + str(k1), l1)}", "  res := u.v_int - t.v_int"]
        return method(name, P, [("p", "amt_0")], ro(P), ["1 < n", cl.method_text("n")], ["0 <= res"], body, rets=" returns (res: Int)")

    head = alloc("alloc_arr_P", P)
    call = caller("f_call", "res := f_x(v, 3, 1/2)", P, "alloc_arr_P", 3,
                  [[(PX, "int", i), (PY, "int", i + 1)] for i in range(3)], mk("v").method_text("3"))
    emit("ts2_two_leaves_each_side", "verified", "(2) two classes, two leaves each: 4 trigger sets; the x chain and the y chain each used through its own terms, a caller",
         head + use("f_x", 0, PX, 1, PX) + use("f_y", 0, PY, 1, PY) + call)
    emit("ts2_two_leaves_each_side_fail", "errors 1", "(2) twin: the callee claims p[1].x >= p[0].y, a cross pairing the clause does not give", head + use("f_cross", 0, PY, 1, PX))


# ---------------- TS3: the largest admitted product, 3 classes x 2 leaves = 8 sets, in f and in f__wf
def ts3():
    ls = [X, Y]

    def mk(p, hi):
        return Clause([(p, 0, ls), (p, 1, ls), (p, 2, ls)], guard_lt("0", hi),
                      lambda v: AND(le(v[(0, PX)], v[(1, PX)]), le(v[(1, PX)], v[(2, PX)]), le(v[(0, PY)], v[(1, PY)]), le(v[(1, PY)], v[(2, PY)])))
    cl = mk("p", "(n - 2)")
    head = alloc("alloc_arr_P", P)

    def use(name, k0, l0, k1, l1, k2, l2):
        body = ["  var t: Ref", "  var m: Ref", "  var u: Ref", f"  t := {leaf('p', off('p') + ' + ' + str(k0), l0)}",
                f"  m := {leaf('p', off('p') + ' + ' + str(k1), l1)}", f"  u := {leaf('p', off('p') + ' + ' + str(k2), l2)}",
                "  res := u.v_int - t.v_int", "  res := res + (m.v_int - m.v_int)"]
        return method(name, P, [("p", "amt_0")], ro(P), ["2 < n", cl.method_text("n")], ["0 <= res"], body, rets=" returns (res: Int)")

    call = caller("f_call", "res := f_y(v, 4, 1/2)", P, "alloc_arr_P", 4,
                  [[(PX, "int", i), (PY, "int", i)] for i in range(4)], mk("v", "(4 - 2)").method_text("4"))
    emit("ts3_eight_sets_method", "verified", "(3) three classes with two leaves each (8 trigger sets): a callee uses the y chain, another the x chain, a caller proves the 8-set PRE row",
         head + use("f_y", 0, PY, 1, PY, 2, PY) + use("f_x", 0, PX, 1, PX, 2, PX) + call)
    emit("ts3_eight_sets_method_fail", "errors 1", "(3) twin: the callee claims p[2].x - p[0].y >= 0, which the clause does not give", head + use("f_cross", 0, PY, 1, PY, 2, PX))
    # f__wf: requires(n >= 3) requires(p[1].x >= 0) requires(100 / (p[2].x - p[0].x + 1) >= 0)
    m = "f_eight__0"
    gs = [(gname(m, "p", path, "pre"), "int") for path, _ in ls]
    gx, gy = gs[0][0], gs[1][0]
    wfcl = cl.wf_text(lambda j, path: gname(m, "p", path, "pre"))
    scal = [("hv_e0_m0_pre", "int"), ("hv_e1_m0_pre", "int"), ("hv_e2_m0_pre", "int")]
    ties = [(gx, "p", "1", "hv_e0_m0_pre"), (gx, "p", "2", "hv_e1_m0_pre"), (gx, "p", "0", "hv_e2_m0_pre")]
    pre = WF_PRE(["p"])
    pre_q = AND(pre, f"(n >= 3)", wfcl, "(hv_e0_m0_pre >= 0)")

    def body(name, expr_row):
        r = frame_rows(m, "p", cl)
        r += [asst("OVERFLOW n-2", AND(pre, "(n >= 3)"), f"!(((n - 2) < {LO}) || ({HI} < (n - 2)))")]
        r += [asst("P1", AND(pre, "(n >= 3)", wfcl), f"({off('p')} <= {off('p')} + 1) && ({off('p')} + 1 < {off('p')} + n)")]
        r += [asst("P2", AND(pre, "(n >= 3)", wfcl), f"({off('p')} <= {off('p')} + 2) && ({off('p')} + 2 < {off('p')} + n)")]
        r += [asst("P0", AND(pre, "(n >= 3)", wfcl), f"({off('p')} <= {off('p')} + 0) && ({off('p')} + 0 < {off('p')} + n)")]
        r += [asst("DIV", pre_q, expr_row)]
        return wf_head(name, ["p"], gs, scal, ties) + r + ["}", ""]

    dom3 = domain("Hvq_f_eight__0", [f"{g}(s: Int): Int" for g, _ in gs])
    emit("ts3_eight_sets_wf", "verified", "(3) f__wf with 8 sets: the divisor p[2].x - p[0].x + 1 is at least 1 by the clause, instantiated through the reads of p[0].x, p[1].x, p[2].x",
         dom3 + body(f"{m}__wf", f"((hv_e1_m0_pre - hv_e2_m0_pre) + 1) != 0"))
    emit("ts3_eight_sets_wf_fail", "errors 1", "(3) twin: the divisor p[0].x - p[2].x + 1 may be 0 (p[2].x = p[0].x + 1)",
         dom3 + body(f"{m}__wf", f"((hv_e2_m0_pre - hv_e1_m0_pre) + 1) != 0"))


# ---------------- TS4: nested member steps v[i].t.x, beside the sibling k
def ts4():
    TX, TY, TK = ((0, 0), "int"), ((0, 1), "int"), ((1,), "int")

    def mk(p, hi):
        return Clause([(p, 0, [TX, TK])], guard_lt("0", hi), lambda v: AND(ge(v[(0, TX[0])], "1"), le(v[(0, TX[0])], v[(0, TK[0])])))
    head = alloc("alloc_arr_T", T)

    def use(name, path, ens):
        body = ["  var t: Ref", f"  t := {leaf('p', off('p') + ' + 1', path)}", "  res := t.v_int"]
        return method(name, T, [("p", "amt_0")], ro(T), ["1 < n", mk("p", "n").method_text("n")], [ens], body, rets=" returns (res: Int)")

    call = caller("f_call", "res := f_tx(v, 2, 1/2)", T, "alloc_arr_T", 2,
                  [[(TX[0], "int", 1), (TY[0], "int", -7), (TK[0], "int", 2)] for i in range(2)], mk("v", "2").method_text("2"))
    emit("ts4_nested", "verified", "(4) nested steps: the fact used through v[1].t.x (1 <= t.x) and through v[1].k (1 <= k), a caller",
         head + use("f_tx", TX[0], "1 <= res") + use("f_k", TK[0], "1 <= res") + call)
    emit("ts4_nested_fail", "errors 1", "(4) twin: the callee claims 1 <= v[1].t.y, the sibling leaf of t.x that the clause says nothing about",
         head + use("f_ty", TY[0], "1 <= res"))
    m = "f_nested__0"
    gx, gk = gname(m, "p", TX[0], "pre"), gname(m, "p", TK[0], "pre")
    cl = mk("p", "n")
    wfcl = cl.wf_text(lambda j, path: gname(m, "p", path, "pre"))
    pre = WF_PRE(["p"])

    def wf(expr):
        r = frame_rows(m, "p", cl)
        r += [asst("P1", AND(pre, "(n >= 2)", wfcl), f"({off('p')} + 1 < {off('p')} + n)")]
        r += [asst("DIV", AND(pre, "(n >= 2)", wfcl), expr)]
        return wf_head(f"{m}__wf", ["p"], [(gx, "int"), (gk, "int")], [("hv_e0_m0_0_pre", "int"), ("hv_e1_m1_pre", "int")],
                       [(gx, "p", "1", "hv_e0_m0_0_pre"), (gk, "p", "1", "hv_e1_m1_pre")]) + r + ["}", ""]

    dom4 = domain("Hvq_f_nested__0", [f"{gx}(s: Int): Int", f"{gk}(s: Int): Int"])
    emit("ts4_nested_wf", "verified", "(4) f__wf, nested leaf ghost (_m0_m0) beside the sibling's (_m1): divisor v[1].t.x is not 0", dom4 + wf("hv_e0_m0_0_pre != 0"))
    emit("ts4_nested_wf_fail", "errors 1", "(4) twin: the divisor v[1].t.x - 1 may be 0", dom4 + wf("(hv_e0_m0_0_pre - 1) != 0"))


# ---------------- TS5: a bool leaf and a pointer leaf
def ts5():
    BU, BV, BL = ((0,), "bool"), ((1,), "int"), ((2,), "ptr")

    def used(p, hi):
        return Clause([(p, 0, [BU, BV])], guard_lt("0", hi), lambda v: f"({cmpi('!' + v[(0, BU[0])])} || ({v[(0, BV[0])]} >= 0))")

    def nolink(p, hi):
        return Clause([(p, 0, [BL])], guard_lt("0", hi), lambda v: eq(v[(0, BL[0])], "null"))
    head = alloc("alloc_arr_Q", Q)

    def use(name, ens_pre, ens_post, body_extra):
        body = ["  var t: Ref", "  var u: Ref", "  var w: Ref", f"  t := {leaf('p', off('p') + ' + 1', BU[0])}",
                f"  u := {leaf('p', off('p') + ' + 1', BV[0])}", f"  w := {leaf('p', off('p') + ' + 1', BL[0])}"] + body_extra
        return method(name, Q, [("p", "amt_0")], ro(Q), ["1 < n", used("p", "n").method_text("n"), nolink("p", "n").method_text("n")] + ens_pre,
                      ens_post, body, rets=" returns (res: Int)")

    good = use("f_q", [], ["0 <= res", "p != null"],
               ["  res := 0", "  if (t.v_bool) {", "    res := u.v_int", "  }", "  assert w.v_ptr_int == null //NULL"])
    call = caller("f_call", "res := f_q(v, 2, 1/2)", Q, "alloc_arr_Q", 2,
                  [[(BU[0], "bool", "true"), (BV[0], "int", 3), (BL[0], "ptr", "null")], [(BU[0], "bool", "false"), (BV[0], "int", -5), (BL[0], "ptr", "null")]],
                  AND(used("v", "2").method_text("2"), nolink("v", "2").method_text("2")))
    emit("ts5_bool_ptr", "verified", "(5) a bool leaf (memory guard !used || v >= 0) and a pointer leaf (link == null): a callee uses both through their terms, a caller", head + good + call)
    bad = use("f_q", [], ["0 <= res", "p != null"], ["  res := u.v_int"])
    emit("ts5_bool_ptr_fail", "errors 1", "(5) twin: the callee reads v without the used guard: 0 <= res is not given", head + bad)
    badlink = use("f_q", [], ["0 <= res", "p != null"], ["  res := 0", "  assert w.v_ptr_int != null //NONNULL"])
    emit("ts5_bool_ptr_link_fail", "errors 1", "(5) twin: the pointer leaf claims non-null", head + badlink)
    # f__wf: ghosts Bool, Int, Ref
    m = "f_qw__0"
    gu, gv, gl = gname(m, "p", BU[0], "pre"), gname(m, "p", BV[0], "pre"), gname(m, "p", BL[0], "pre")
    cu, cn = used("p", "n"), nolink("p", "n")
    nm = lambda j, path: gname(m, "p", path, "pre")
    wfcu, wfcn = cu.wf_text(nm), cn.wf_text(nm)
    pre = WF_PRE(["p"])

    def wf(expr):
        r = frame_rows(m, "p", cu) + frame_rows(m, "p", cn)
        r += [asst("P1", AND(pre, "(n >= 2)"), f"({off('p')} + 1 < {off('p')} + n)")]
        r += [asst("DIV", AND(pre, "(n >= 2)", wfcu, wfcn, "hv_e0_m0_pre"), expr)]
        return wf_head(f"{m}__wf", ["p"], [(gu, "bool"), (gv, "int"), (gl, "ptr")], [("hv_e0_m0_pre", "bool"), ("hv_e1_m1_pre", "int"), ("hv_e2_m2_pre", "ptr")],
                       [(gu, "p", "1", "hv_e0_m0_pre"), (gv, "p", "1", "hv_e1_m1_pre"), (gl, "p", "1", "hv_e2_m2_pre")]) + r + ["}", ""]

    dom5 = domain("Hvq_f_qw__0", [f"{gu}(s: Int): Bool", f"{gv}(s: Int): Int", f"{gl}(s: Int): Ref"])
    emit("ts5_bool_ptr_wf", "verified", "(5) f__wf: Bool, Int and Ref ghosts: under used, the divisor v + 1 is not 0", dom5 + wf("(hv_e1_m1_pre + 1) != 0"))
    emit("ts5_bool_ptr_wf_fail", "errors 1", "(5) twin: under used, the divisor v may be 0", dom5 + wf("hv_e1_m1_pre != 0"))


# ---------------- TS6: fact (c), per leaf: two parameters on one block
def ts6():
    m = "f_two__0"
    px = lambda path: gname(m, "p", path, "pre")
    qx = lambda path: gname(m, "q", path, "pre")
    gpx, gpy, gqx, gqy = px(PX), px(PY), qx(PX), qx(PY)
    cp = Clause([("p", 0, [X])], guard_lt("0", "n"), lambda v: ge(v[(0, PX)], "1"))
    cq = Clause([("q", 0, [X, Y])], guard_lt("0", "n"), lambda v: AND(ge(v[(0, PX)], "0"), ge(v[(0, PY)], "0")))
    cpx = cp.wf_text(lambda j, path: px(path))
    cqx = cq.wf_text(lambda j, path: qx(path))
    pre = WF_PRE(["p", "q"])
    cc = [fact_c(gpx, gqx, "p", "q"), fact_c(gpy, gqy, "p", "q")]
    cc_wrong = [fact_c(gpx, gqx, "p", "q"), fact_c(gpy, gqy, "p", "q"), fact_c(gpx, gqy, "p", "q")]

    def wf(expr, facts, eqp=True, scalar_path=PX):
        r = frame_rows(m, "p", cp) + frame_rows(m, "q", cq)
        r += [asst("P0", AND(pre, "(0 < n)"), f"({off('q')} + 0 < {off('q')} + n)")]
        extra = (["(q == p)"] if eqp else [])
        r += [asst("DIV", AND(pre, "(0 < n)", cpx, cqx, *extra), expr)]
        sc = f"hv_e0_m{scalar_path[0]}_pre"
        g = qx(scalar_path)
        return wf_head(f"{m}__wf", ["p", "q"], [(gpx, "int"), (gpy, "int"), (gqx, "int"), (gqy, "int")], [(sc, "int")],
                       [(g, "q", "0", sc)], extra=facts) + r + ["}", ""]

    dom6 = domain("Hvq_f_two__0", [f"{g}(s: Int): Int" for g in (gpx, gpy, gqx, gqy)])
    emit("ts6_fact_c", "verified", "(6) fact (c) per leaf: q == p, p's clause says x >= 1, q's says x, y >= 0: 100 / q[0].x is safe only through (c) between the x ghosts",
         dom6 + wf("hv_e0_m0_pre != 0", cc))
    emit("ts6_fact_c_fail_other_leaf", "errors 1", "(6) twin: 100 / q[0].y: (c) relates equal leaf paths only, so y may be 0",
         dom6 + wf("hv_e0_m1_pre != 0", cc, scalar_path=PY))
    emit("ts6_fact_c_fail_no_alias", "errors 1", "(6) twin: without q == p (no offset equality), 100 / q[0].x is not safe",
         dom6 + wf("hv_e0_m0_pre != 0", cc, eqp=False))
    emit("ts6_fact_c_wrong_cross_evidence", "verified", "(6) EVIDENCE, never to emit: a (c) fact that crosses leaves (p.x == q.y) proves the wrong contract 100 / q[0].y",
         dom6 + wf("hv_e0_m1_pre != 0", cc_wrong, scalar_path=PY))


# ---------------- TS7: fact (d), per leaf: the keep fact of a reads_range
def ts7():
    m = "f_keep__0"
    pre_g = lambda path: gname(m, "p", path, "pre")
    post_g = lambda path: gname(m, "p", path, "post")
    gax, gay, gbx, gby = pre_g(PX), pre_g(PY), post_g(PX), post_g(PY)
    cpre = Clause([("p", 0, [X, Y])], guard_lt("0", "n"), lambda v: AND(ge(v[(0, PX)], "1"), ge(v[(0, PY)], "0")))
    cpost = Clause([("p", 0, [X, Y])], guard_lt("0", "n"), lambda v: AND(ge(v[(0, PX)], "0"), ge(v[(0, PY)], "0")))
    wpre = cpre.wf_text(lambda j, path: pre_g(path))
    wpost = cpost.wf_text(lambda j, path: post_g(path))
    pre = WF_PRE(["p"])

    def wf(expr, facts, path=PX):
        r = frame_rows(m, "p", cpre, "pre") + frame_rows(m, "p", cpost, "post")
        r += [asst("P0", AND(pre, "(0 < n)"), f"({off('p')} + 0 < {off('p')} + n)")]
        r += [asst("DIV", AND(pre, pre, "(0 < n)", wpre, wpost), expr)]
        sc = f"hv_e0_m{path[0]}_post"
        return wf_head(f"{m}__wf", ["p"], [(gax, "int"), (gay, "int"), (gbx, "int"), (gby, "int")], [(sc, "int")],
                       [(post_g(path), "p", "0", sc)], extra=facts) + r + ["}", ""]

    dfacts = [fact_d(gbx, gax, "p"), fact_d(gby, gay, "p")]
    cross = [fact_d(gbx, gax, "p"), fact_d(gby, gay, "p"), fact_d(gby, gax, "p")]
    dom7 = domain("Hvq_f_keep__0", [f"{g}(s: Int): Int" for g in (gax, gay, gbx, gby)])
    emit("ts7_fact_d", "verified", "(7) fact (d) per leaf: the post-state 100 / p[0].x is safe only through the keep fact of the x ghosts (pre clause x >= 1)",
         dom7 + wf("hv_e0_m0_post != 0", dfacts))
    emit("ts7_fact_d_fail_other_leaf", "errors 1", "(7) twin: 100 / p[0].y in the post state: y may be 0",
         dom7 + wf("hv_e0_m1_post != 0", dfacts, PY))
    emit("ts7_fact_d_fail_no_keep", "errors 1", "(7) twin: without the keep facts (an owns_range), the post-state x is not above 0",
         dom7 + wf("hv_e0_m0_post != 0", []))
    emit("ts7_fact_d_wrong_cross_evidence", "verified", "(7) EVIDENCE, never to emit: a keep fact that crosses leaves (post y == pre x) proves 100 / p[0].y",
         dom7 + wf("hv_e0_m1_post != 0", cross, PY))


# ---------------- TS8: a marked root (ref_to_uninit / must_init) with a member step
def ts8():
    head = alloc("alloc_arr_P", P)
    cl = Clause([("p", 0, [X, Y])], guard_lt("0", "2"), lambda v: AND(eq(v[(0, PX)], "0"), ge(v[(0, PY)], "0")))
    pre_unit = atoms("requires", P, "p", "2", init=False)
    post_unit = atoms("ensures", P, "p", "2", init=True)

    def fill(name, skip=None):
        h = [f"method {name}(p: Ref, amt_0: Perm)", "  requires (none < amt_0) && (amt_0 < write)",
             f"  requires (p == null) || ({shape1('p')})", "  requires p != null", f"  requires ({off('p')} + 2) <= len(block_of(p))"]
        h += pre_unit + ["  requires acc(lvloc(block_of(p)).lv, amt_0)", "  ensures p != null", f"  ensures ({off('p')} + 2) <= len(block_of(p))"]
        h += post_unit + ["  ensures acc(lvloc(block_of(p)).lv, amt_0)", f"  ensures {cl.method_text('2')}"]
        h += ["{", "  var tw: Ref"]
        for i in range(2):
            for path, val in ((PX, 0), (PY, 5)):
                if (i, path) == skip:
                    continue
                h += writes("p", path, "int", f"{off('p')} + {i}", val)
        return h + ["}", ""]

    use = ["method f_use()", "{", "  var v: Ref", "  var res: Int", "  var t: Ref", "  v := alloc_arr_P(2)",
           "  f_fill(v, 1/2)", f"  t := {leaf('v', '1', PY)}", "  res := t.v_int", "  assert 0 <= res //GE", "}", ""]
    emit("ts8_marked_post", "verified", "(8) a marked (ref_to_uninit) root: the post-state clause over members is framed by the initialized ensures atoms; the caller reads one member",
         head + fill("f_fill") + use)
    emit("ts8_marked_post_fail", "errors 2", "(8) twin: p[1].y is not written: the ensures d_int row (initialization) and the clause fail",
         head + fill("f_fill", skip=(1, PY)))
    # the pre-state forall of a marked root: no site frames a read, so the framing row of the class is `false`
    m = "f_marked__0"
    g = gname(m, "p", PX, "pre")
    pre = WF_PRE1("p").replace("+ n)", "+ 2)").replace("(0 <= n)", "(0 <= 2)")
    iv = f"(q0 - {off('p')})"
    frame = f"forall q0: Int :: {{ {g}(q0) }} ((({LO} <= {iv}) && ({iv} <= {HI})) && (!{guard_lt('0', '2')(iv)})) ==> false"
    wf = [f"method {m}__wf(p: Ref, amt_0: Perm)", "  requires (none < amt_0) && (amt_0 < write)", f"  requires (p == null) || ({shape1('p')})",
          gfact_a(g, "int"), "  decreases", "{", asst("MARKED", pre, frame), "}", ""]
    emit("ts8_marked_pre_fail", "errors 1", "(8) a pre-state read under a binder of a marked root's member: no disjunct frames it, the row fails (the encoder's marked rule refuses first)",
         domain("Hvq_f_marked__0", [f"{g}(s: Int): Int"]) + wf)


os.makedirs(OUT, exist_ok=True)
for fn in (ts1, ts2, ts3, ts4, ts5, ts6, ts7, ts8):
    fn()
