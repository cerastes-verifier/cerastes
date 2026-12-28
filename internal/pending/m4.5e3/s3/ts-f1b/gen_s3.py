#!/usr/bin/env python3
"""T-S for F1b and A2 (M4.5e3 session 3): hand-built Viper, rows spelled as the lowering writes them at the base 4bec32d516 (scalar
loops, checks and old-in-invariant copied from forall_fill_local, forall_copy_loop, forall_sorted_loop, forall_check_local,
forall_check_owns_range, old_loop_entry_reads_range; leaf receivers and per-leaf places from range_struct_loop, array_struct_loop).
Usage: gen_s3.py <prelude.vpr> <outdir>.  Hand-built text, not emitted by the tool, not linted, no inhale or assume.
First line: the expected outcome written BEFORE the run."""
import os
import sys

SRC, OUT = sys.argv[1], sys.argv[2]
os.makedirs(OUT, exist_ok=True)
src = open(SRC).read().split("\n")
b0 = next(i for i, l in enumerate(src) if l.startswith("// cerastes:domain-ok"))
b1 = next(i for i, l in enumerate(src) if l == "}" and i > b0)
dom = src[b0:b1 + 1]
k = next(i for i, l in enumerate(dom) if "function lvloc" in l)
dom = dom[:k + 1] + ["  unique function GB_g__0(): Block"] + dom[k + 1:]
FIELDS = ["field v_int: Int", "field d_int: Bool", "field v_long: Int", "field d_long: Bool",
          "field v_bool: Bool", "field d_bool: Bool", "field lv: Bool"]
PRELUDE = "\n".join(FIELDS + [""] + dom)

LO, HI = "(-2147483648)", "2147483647"
FLD = {"int": ("v_int", "d_int", "0", LO, HI), "long": ("v_long", "d_long", "0", "(-9223372036854775808)", "9223372036854775807"),
       "bool": ("v_bool", "d_bool", "false", None, None)}


class S:
    def __init__(self, leaves):
        self.leaves = leaves


P = S([(0, "int"), (1, "long")])
I2 = S([(0, "int"), (1, "int")])
Q = S([(0, "bool"), (1, "int")])


def emit(name, expect, comment, body):
    with open(os.path.join(OUT, name + ".vpr"), "w") as f:
        f.write(f"// expect: {expect}\n// {comment}\n// (hand-built T-S fixture of M4.5e3 session 3; not emitted by the tool)\n")
        f.write(PRELUDE + "\n\n")
        f.write("\n".join(body) + "\n")


def cm(c):
    return f"((({c}) ? 1 : 0) != 0)"


def elem(x, k):
    return f"loc(block_of({x}), {k})"


def lf(x, k, j):
    return f"loc(member({elem(x, k)}, {j}), 0)"


def off(x):
    return f"offset_of({x})"


def iv(x, q, c=0):
    d = f"({q} - {off(x)})"
    return d if c == 0 else f"({d} - {c})"


def ty(x, q, c=0):
    return f"(({LO} <= {iv(x, q, c)}) && ({iv(x, q, c)} <= {HI}))"


def NG(t, hi):
    return cm("!" + cm(cm(f"0 <= {t}") + " && " + cm(f"{t} < {hi}")))


# ---- sites: D(E) is the slot test of one site
def D_range(p, n):
    return lambda E: f"(((block_of({E}) == block_of({p})) && ({off(p)} <= offset_of({E}))) && (offset_of({E}) < ({off(p)} + {n})))"


def D_array(v, N):
    return lambda E: f"(((block_of({E}) == block_of({v})) && (0 <= offset_of({E}))) && (offset_of({E}) < {N}))"


def D_cell(p):
    return lambda E: f"((block_of({E}) == block_of({p})) && (offset_of({E}) == {off(p)}))"


def D_or(*ds):
    def f(E):
        r = ds[0](E)
        for d in ds[1:]:
            r = f"({r} || {d(E)})"
        return r
    return f


def D_none():
    return lambda E: "false"


def BND(x, q):
    return f"(!(({q} < 0) || (len(block_of({x})) <= {q})))"


def rd(x, q, j, kind, guard):
    v, d, zero, _, _ = FLD[kind]
    return f"({guard} ? {lf(x, q, j)}.{v} : {zero})"


def rows(x, hi, j, kind, D, c=0, q="q0", S_=None, bound=False, tag="", path=None, other=None, D_flag=None, hi_flag=None):
    """the framing row and, for invariants, the bound and flag rows of one leaf read.
    path: a term conjoined to the antecedent (the memory guard); other: further trigger terms"""
    v, d, zero, _, _ = FLD[kind]
    t = lf(x, q, j)
    sets = "{ " + t + " }" + "".join(" { " + o + " }" for o in (other or []))
    base = f"{ty(x, q, c)} && (!{NG(iv(x, q, c), hi)})"
    if path:
        base = f"(({base}) && {path})"
    E = elem(x, q)
    frame = lambda tagx: f"  assert {S_} ==> (forall {q}: Int :: {sets} ({base}) ==> {D(E)}) //{tagx}"
    g = BND(x, q) if bound else (D_flag or D)(E)
    ante = f"{ty(x, q, c)} && ((!{NG(iv(x, q, c), hi_flag or hi)}) && {g})"
    if path:
        ante = f"{ty(x, q, c)} && (((!{NG(iv(x, q, c), hi_flag or hi)}) && {path}) && {g})"
    fl = f"    invariant {S_} ==> (forall {q}: Int :: {sets} ({ante}) ==> ({g} ? {t}.{d} : false)) //FLAG{tag}"
    bl = f"    invariant {S_} ==> (forall {q}: Int :: {sets} ({base}) ==> {BND(x, q)}) //BOUNDLINE{tag}"
    return frame, bl, fl


def qf(x, hi, leaves, body, decl="q0: Int", trig=None, ante=None):
    """leaves: [(j, kind)]; body(read) -> term"""
    if trig is None:
        trig = " ".join("{ " + lf(x, "q0", j) + " }" for j, _ in leaves)
    ante = ante or ty(x, "q0")
    return f"(forall {decl} :: {trig} {ante} ==> " + cm(NG(iv(x, "q0"), hi) + " || " + cm(body)) + ")"


def atoms(kw, st, p, n):
    rng = f"(({off(p)} <= k) && (k < ({off(p)} + {n})))"
    r = [f"  {kw} forall k: Int :: {{ {elem(p, 'k')} }} {rng} ==> (" +
         " && ".join(f"(len(member({elem(p, 'k')}, {j})) == 1)" for j, _ in st.leaves) + ")"]
    for j, kind in st.leaves:
        v, d, _, lo, hi = FLD[kind]
        t = lf(p, "k", j)
        h = f"  {kw} forall k: Int :: {{ {t} }} {rng} ==>"
        r += [f"{h} acc({t}.{v})", f"{h} acc({t}.{d})", f"{h} {t}.{d}"]
        if lo:
            r.append(f"{h} (({lo} <= {t}.{v}) && ({t}.{v} <= {hi}))")
    return r


def shape(kw, p, n):
    return [f"  {kw} {p} != null",
            f"  {kw} ({p} == null) || ((({p} == loc(block_of({p}), offset_of({p}))) && (0 <= offset_of({p}))) && (offset_of({p}) <= len(block_of({p}))))",
            f"  {kw} 0 <= {n}", f"  {kw} (offset_of({p}) + {n}) <= len(block_of({p}))"]


def places_inv(p, st, rng_of, kept, ghost_lbl="lh_0"):
    """the loop's places of one range or array root: per leaf acc v, acc d, the d and range implications, and values-kept"""
    r = []
    for j, kind in st.leaves:
        v, d, _, lo, hi = FLD[kind]
        t = lf(p, "k", j)
        h = f"    invariant forall k: Int :: {{ {t} }} {rng_of} ==>"
        r += [f"{h} acc({t}.{v}) //PL", f"{h} acc({t}.{d}) //PL"]
        r.append(f"    invariant forall k: Int :: {{ {t} }} ({rng_of} && old[{ghost_lbl}]({t}.{d})) ==> {t}.{d} //PL")
        if lo:
            r.append(f"    invariant forall k: Int :: {{ {t} }} ({rng_of} && {t}.{d}) ==> (({lo} <= {t}.{v}) && ({t}.{v} <= {hi})) //PL")
        if j in kept:
            r.append(f"    invariant forall k: Int :: {{ {t} }} {rng_of} ==> ({t}.{v} == old[{ghost_lbl}]({t}.{v})) //PL")
    return r


def place_asserts(p, st, rng_of, tag="PLACE"):
    r = []
    for j, kind in st.leaves:
        v, d, _, _, _ = FLD[kind]
        t = lf(p, "k", j)
        r += [f"  assert forall k: Int :: {{ {t} }} {rng_of} ==> acc({t}.{v}) //{tag}",
              f"  assert forall k: Int :: {{ {t} }} {rng_of} ==> acc({t}.{d}) //{tag}"]
    return r


def store(x, idx, j, kind, val):
    v, d, _, _, _ = FLD[kind]
    return [f"    tw := {lf(x, idx, j)}", f"    assert !((perm(tw.{v}) != write) || (perm(tw.{d}) != write)) //WPERM",
            f"    tw.{v} := {val}", f"    tw.{d} := true"]


# ============================================================================================ loops over a parameter's range
def range_loop(name, expect, comment, st, writes, kept, frames, flags, clause, requires=(), ensures=(), pre_extra=(), start="0",
               n_guard="p_n", cell_places=None, extra_params=(), extra_requires=(), extra_places=(), after=()):
    """frames: list of frame-row lambdas; flags: list of invariant row strings"""
    stored = {FLD[kind][0] for _, kind, _ in writes}
    kept = tuple(j for j, kind in st.leaves if FLD[kind][0] not in stored)
    params = ["p_p: Ref", "p_n: Int"] + list(extra_params)
    h = [f"method {name}({', '.join(params)})", f"  requires ({LO} <= p_n) && (p_n <= {HI})"]
    if cell_places is None:
        h += shape("requires", "p_p", "p_n") + atoms("requires", st, "p_p", "p_n")
    else:
        h += cell_places
    h += ["  requires acc(lvloc(block_of(p_p)).lv)"] + [f"  requires {r}" for r in extra_requires] + [f"  requires {r}" for r in requires]
    if cell_places is None:
        h += shape("ensures", "p_p", "p_n") + atoms("ensures", st, "p_p", "p_n")
    h += [f"  ensures {e} //POST" for e in ensures]
    rng = "((offset_of(p_p) <= k) && (k < (offset_of(p_p) + p_n)))"
    b = ["{", "  var v_p: Ref", "  var v_n: Int", "  var v_i: Int", "  var tw: Ref", "  var kl_0: Perm", "  v_p := p_p", "  v_n := p_n"]
    b += list(pre_extra) + [f"  v_i := {start}", "  kl_0 := perm(lvloc(block_of(p_p)).lv)"]
    if cell_places is None:
        b += place_asserts("p_p", st, rng)
    b += [fr("FRAME entry") for fr in frames]
    b += ["  label lh_0", "  while (v_i < v_n)", f"    invariant ({LO} <= v_i) && (v_i <= {HI})"]
    b += ["    invariant (p_p != null) ==> acc(lvloc(block_of(p_p)).lv, kl_0)"]
    if cell_places is None:
        b += places_inv("p_p", st, rng, kept)
    b += list(extra_places)
    b += [f"    invariant (0 <= v_i) && (v_i <= v_n) //SC"]
    b += flags + [f"    invariant {clause} //CLAUSE", "  {"]
    if cell_places is None and writes:
        b += ["    assert !((offset_of(v_p) + v_i < 0) || (len(block_of(v_p)) <= offset_of(v_p) + v_i)) //BOUND"]
    for j, kind, val in writes:
        b += store("v_p", "offset_of(v_p) + v_i", j, kind, val)
    b += ["    v_i := v_i + 1", "    assert !(perm(lvloc(block_of(p_p)).lv) < kl_0) //LIVE"]
    if cell_places is None:
        b += place_asserts("p_p", st, rng)
    b += [fr("FRAME back") for fr in frames]
    b += ["  }"] + list(after) + ["}", ""]
    emit(name, expect, comment, h + b)


S0 = "((0 <= v_i) && (v_i <= v_n))"


def fill_family():
    """p[i].x = w; invariant forall k < i: p[k].x == 1; struct P {int x; long y}"""
    st = P
    D = D_range("p_p", "p_n")
    fr, _, fl = rows("v_p", "v_i", 0, "int", D, S_=S0)
    cl = qf("v_p", "v_i", [(0, "int")], f"{rd('v_p', 'q0', 0, 'int', D(elem('v_p', 'q0')))} == 1")
    ens_x = qf("p_p", "p_n", [(0, "int")], f"{rd('p_p', 'q0', 0, 'int', D(elem('p_p', 'q0')))} == 1")
    ens_y = lambda v: qf("p_p", "p_n", [(1, "long")], f"{rd('p_p', 'q0', 1, 'long', D(elem('p_p', 'q0')))} == {v}")
    req_y = [qf("p_p", "p_n", [(1, "long")], f"{rd('p_p', 'q0', 1, 'long', D(elem('p_p', 'q0')))} == 5")]

    def one(name, expect, comment, writes=((0, "int", "1"),), start="0", ens=(ens_x, ens_y(5)), fr_=None, fl_=None, cl_=None, kept=(1,), pre=(), more=()):
        range_loop(name, expect, comment, st, writes, kept, fr_ if fr_ is not None else [fr], fl_ if fl_ is not None else [fl],
                   cl_ or cl, requires=req_y, ensures=ens, start=start, pre_extra=pre, extra_requires=more)

    one("r1_fill", "verified", "fill p[i].x = 1, invariant over k < i; y (long) kept by the automatic conjunct; ensures x == 1 and y == 5")
    one("r1_fill_wrong", "errors 1", "twin: the body writes 2 (invariant-preserved)", writes=((0, "int", "2"),))
    one("r1_fill_skip", "errors 1", "twin: the body writes nothing (invariant-preserved; a range's x is already initialized by requires)", writes=())
    one("r1_fill_entry", "errors 1", "twin: i starts at 1 (p[0].x unknown): invariant-entry", start="1", more=("1 <= p_n",))
    one("r1_fill_post", "errors 1", "twin: ensures y == 6 (the kept sibling says 5)", ens=(ens_x, ens_y(6)))


def past_family():
    """invariant forall k < n+1: p[k].x >= 0, p[n] is outside the range: the framing row is what rejects"""
    st = P
    D = D_range("p_p", "p_n")
    req = [qf("p_p", "p_n", [(0, "int")], f"{rd('p_p', 'q0', 0, 'int', D(elem('p_p', 'q0')))} >= 0")]
    hi = "(v_n + 1)"

    def one(name, expect, comment, frames="right", chain_n="p_n", row_n="p_n", drop_frame=False):
        Dc = D_range("p_p", chain_n)
        Dr = D_range("p_p", row_n)
        fr, _, fl = rows("v_p", hi, 0, "int", Dr, S_=S0, D_flag=Dc)
        cl = qf("v_p", hi, [(0, "int")], f"{rd('v_p', 'q0', 0, 'int', Dc(elem('v_p', 'q0')))} >= 0")
        range_loop(name, expect, comment, st, [], (0, 1), [] if drop_frame else [fr], [fl], cl, requires=req, ensures=())

    one("r2_past_fail", "errors 2", "count v_n + 1: the framing rows fail at entry and at the back edge")
    one("r2_past_noframe", "verified", "PLANTED: framing rows dropped: the wrong program VERIFIES (p[n] reads the dummy 0 >= 0)", drop_frame=True)
    one("r2_past_rowwide", "verified", "PLANTED: the framing row's interval is n + 1, the read chain keeps n: the wrong program VERIFIES", row_n="(p_n + 1)")
    one("r2_past_allwide", "errors 1", "PLANTED: row and chain both n + 1: predicted Silicon's own permission error at the invariant", chain_n="(p_n + 1)", row_n="(p_n + 1)")


def cell_family():
    """a cell atom owns(p->y) only; invariant reads p[0].x (not held): the sibling leaf's place"""
    cell = [
        "  requires (p_p != null) && (p_p == loc(block_of(p_p), offset_of(p_p))) && (0 <= offset_of(p_p)) && (offset_of(p_p) < len(block_of(p_p)))",
        "  requires (len(member(p_p, 0)) == 1) && (len(member(p_p, 1)) == 1)", "  requires 0 <= p_n",
        "  requires acc(loc(member(p_p, 1), 0).v_long) && acc(loc(member(p_p, 1), 0).d_long) && loc(member(p_p, 1), 0).d_long"]
    inv = ["    invariant acc(loc(member(p_p, 1), 0).v_long) && acc(loc(member(p_p, 1), 0).d_long) //PL",
           "    invariant (old[lh_0](loc(member(p_p, 1), 0).d_long)) ==> loc(member(p_p, 1), 0).d_long //PL"]
    D = D_none()
    fr, _, fl = rows("v_p", "1", 0, "int", D, S_=S0)
    cl = qf("v_p", "1", [(0, "int")], f"{rd('v_p', 'q0', 0, 'int', D(elem('v_p', 'q0')))} >= 0")
    range_loop("r3_sibling_right", "errors 2", "owns(p->y) only; the x row has no site (static: the sibling's place gives no disjunct): permission at entry and back edge",
               P, [], (), [fr], [fl], cl, cell_places=cell, extra_places=inv)
    Dbad = D_cell("p_p")
    fr2, _, fl2 = rows("v_p", "1", 0, "int", Dbad, S_=S0)
    cl2 = qf("v_p", "1", [(0, "int")], f"{rd('v_p', 'q0', 0, 'int', Dbad(elem('v_p', 'q0')))} >= 0")
    range_loop("r3_sibling_planted", "errors 1", "PLANTED: the x rows and chain test the slot against y's cell place (same slot test): predicted Silicon's own permission error",
               P, [], (), [fr2], [fl2], cl2, cell_places=cell, extra_places=inv)


def type_family():
    """p: owns nothing for x (cell y only); r: a range of another structure type, equal block and offset"""
    cell = [
        "  requires (p_p != null) && (p_p == loc(block_of(p_p), offset_of(p_p))) && (0 <= offset_of(p_p)) && (offset_of(p_p) < len(block_of(p_p)))",
        "  requires (len(member(p_p, 0)) == 1) && (len(member(p_p, 1)) == 1)", "  requires 0 <= p_n"]
    extra_req = [r.strip()[len("requires "):] for r in shape("requires", "p_r", "p_m") + atoms("requires", P, "p_r", "p_m")]
    extra_req = [f"({LO} <= p_m) && (p_m <= {HI})"] + extra_req + ["(block_of(p_p) == block_of(p_r)) && (offset_of(p_p) == offset_of(p_r))", "p_m == 1"]
    rrng = "((offset_of(p_r) <= k) && (k < (offset_of(p_r) + p_m)))"
    inv = places_inv("p_r", P, rrng, (0, 1))
    for name, expect, comment, D in (
            ("r4_type_right", "errors 2", "p.x framed by no site (the range r is another structure type, static): permission at entry and back edge", D_none()),
            ("r4_type_planted", "verified", "PLANTED: r's range given as p's disjunct (p == r required, C cannot state it): verifies",
             D_range("p_r", "p_m"))):
        fr, _, fl = rows("v_p", "1", 0, "int", D, S_=S0)
        cl = qf("v_p", "1", [(0, "int")], f"{rd('v_p', 'q0', 0, 'int', D(elem('v_p', 'q0')))} >= {LO}")
        range_loop(name, expect, comment, P, [], (), [fr], [fl], cl, cell_places=cell, extra_params=("p_r: Ref", "p_m: Int"),
                   extra_requires=extra_req, extra_places=inv)


def guard_family():
    """two leaves under one binder, a guard that reads memory: !p[i].used || p[i].v >= 0 (struct Q {bool used; int v})"""
    st = Q
    D = D_range("p_p", "p_n")
    E = elem("v_p", "q0")
    used = rd("v_p", "q0", 0, "bool", D(E))
    v = rd("v_p", "q0", 1, "int", D(E))
    t_u, t_v = lf("v_p", "q0", 0), lf("v_p", "q0", 1)
    fru, _, flu = rows("v_p", "v_i", 0, "bool", D, S_=S0)
    frv, _, flv = rows("v_p", "v_i", 1, "int", D, S_=S0, path=used, other=[t_u])
    cl = qf("v_p", "v_i", [(0, "bool"), (1, "int")], f"{cm('!' + used)} || {cm(v + ' >= 0')}")
    E2 = elem("p_p", "q0")
    ens = qf("p_p", "p_n", [(0, "bool"), (1, "int")],
             f"{cm('!' + rd('p_p', 'q0', 0, 'bool', D(E2)))} || {cm(rd('p_p', 'q0', 1, 'int', D(E2)) + ' >= 0')}")
    for name, expect, comment, writes in (
            ("g_used_v", "verified", "used = true, v = 3: the two-leaf invariant with a guard that reads memory", ((0, "bool", "true"), (1, "int", "3"))),
            ("g_used_v_fail", "errors 1", "twin: used = true, v = -1 (invariant-preserved)", ((0, "bool", "true"), (1, "int", "(-1)"))),
            ("g_unused_v", "verified", "used = false, v = -1: holds through the guard", ((0, "bool", "false"), (1, "int", "(-1)")))):
        range_loop(name, expect, comment, st, writes, (), [fru, frv], [flu, flv], cl, ensures=(ens,))


def sorted_family():
    """two slot classes: p[i].x <= p[i + 1].x, struct P"""
    st = P
    D = D_range("p_p", "p_n")
    hi = "(v_i - 1)"

    def frow(q, c, hi_):
        return rows("v_p", hi_, 0, "int", D, c=c, q=q, S_=S0)

    fr0, _, fl0 = frow("q0", 0, hi)
    fr1, _, fl1 = frow("q1", 1, hi)

    def cl_(x, hi_):
        ante = f"({ty(x, 'q0')} && (q1 == (({off(x)} + (q0 - {off(x)})) + 1)))"
        return qf(x, hi_, [(0, "int")], f"{rd(x, 'q0', 0, 'int', D(elem(x, 'q0')))} <= {rd(x, 'q1', 0, 'int', D(elem(x, 'q1')))}",
                  decl="q0: Int, q1: Int", trig=f"{{ {lf(x, 'q0', 0)}, {lf(x, 'q1', 0)} }}", ante=ante)

    for name, expect, comment, val in (
            ("s_sorted", "verified", "two classes: p[i].x = i, invariant sorted below i", "v_i"),
            ("s_sorted_fail", "errors 1", "twin: p[i].x = -v_i (not sorted)", "0 - v_i")):
        fr2, _, fl2 = rows("v_p", "v_i", 0, "int", D, S_=S0)
        want = f"(q0 - {off('v_p')})" if val == "v_i" else f"(0 - (q0 - {off('v_p')}))"
        eqc = qf("v_p", "v_i", [(0, "int")], f"{rd('v_p', 'q0', 0, 'int', D(elem('v_p', 'q0')))} == {want}")
        range_loop(name, expect, comment, st, [(0, "int", val)], (1,), [fr2, fr0, fr1], [fl2, "    invariant " + eqc + " //EQCLAUSE", fl0, fl1],
                   cl_("v_p", hi), ensures=(cl_("p_p", "(p_n - 1)"),))


# ============================================================================================ loops over a local and a global array
def alloc(name, st):
    out = [f"method {name}(n: Int) returns (r: Ref)", "  requires 1 <= n",
           "  ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)",
           "  ensures (lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)",
           f"  ensures forall k: Int :: {{ {elem('r', 'k')} }} ((0 <= k) && (k < n)) ==> (" +
           " && ".join(f"(len(member({elem('r', 'k')}, {j})) == 1)" for j, _ in st.leaves) + ")"]
    for j, kind in st.leaves:
        v, d, _, _, _ = FLD[kind]
        t = lf("r", "k", j)
        head = f"  ensures forall k: Int :: {{ {t} }} ((0 <= k) && (k < n)) ==>"
        out += [f"{head} acc({t}.{v})", f"{head} acc({t}.{d})", f"{head} (!{t}.{d})"]
    out += ["  decreases _", ""]
    return out


def start_g(vals):
    out = ["method program_start()", "  ensures (len(GB_g__0()) == 3) && (lvloc(GB_g__0()) == loc(GB_g__0(), (-2)))",
           f"  ensures forall k: Int :: {{ loc(GB_g__0(), k) }} ((0 <= k) && (k < 3)) ==> ((len(member(loc(GB_g__0(), k), 0)) == 1) && (len(member(loc(GB_g__0(), k), 1)) == 1))"]
    for j, kind in P.leaves:
        v, d, _, _, _ = FLD[kind]
        t = f"loc(member(loc(GB_g__0(), k), {j}), 0)"
        head = f"  ensures forall k: Int :: {{ {t} }} ((0 <= k) && (k < 3)) ==>"
        out += [f"{head} acc({t}.{v})", f"{head} acc({t}.{d})", f"{head} {t}.{d}"]
    for i, (x, y) in enumerate(vals):
        out += [f"  ensures loc(member(loc(GB_g__0(), {i}), 0), 0).v_int == {x}", f"  ensures loc(member(loc(GB_g__0(), {i}), 1), 0).v_long == {y}"]
    out += ["  ensures acc(lvloc(GB_g__0()).lv)", "  decreases _", ""]
    return out


def array_loop(name, expect, comment, writes, frames, rowlist, clause, init=(), start="0", bound_="3", glob=None, after=(), kept=(), S_=None):
    """rowlist: invariant row strings in order (bound, flag per leaf)"""
    stored = {FLD[kind][0] for _, kind, _ in writes}
    kept = tuple(j for j, kind in P.leaves if FLD[kind][0] not in stored)
    root = "v_v" if glob is None else "ga_g"
    rng = "((0 <= k) && (k < 3))"
    st = P
    h = [f"method {name}()", "{", "  var v_v: Ref", "  var ga_g: Ref", "  var tw: Ref", "  var v_i: Int", "  var kl_0: Perm"]
    if glob is None:
        h += ["  v_v := alloc_arr_P(3)"]
        for i, j, kind, val in init:
            h += [f"  tw := {lf('v_v', f'offset_of(v_v) + {i}', j)}", f"  tw.{FLD[kind][0]} := {val}", f"  tw.{FLD[kind][1]} := true"]
    else:
        h += ["  program_start()", "  ga_g := loc(GB_g__0(), 0)"]
    h += [f"  v_i := {start}"] + place_asserts(root, st, rng) + [f"  kl_0 := perm(lvloc(block_of({root})).lv)"]
    h += [fr("FRAME entry") for fr in frames]
    h += ["  label lh_0", f"  while (v_i < {bound_})", f"    invariant ({LO} <= v_i) && (v_i <= {HI})",
          f"    invariant acc(lvloc(block_of({root})).lv, kl_0)"]
    h += places_inv(root, st, rng, kept)
    h += [f"    invariant (0 <= v_i) && (v_i <= 3) //SC"] + rowlist + [f"    invariant {clause} //CLAUSE", "  {"]
    h += [f"    assert !((offset_of({root}) + v_i < 0) || (len(block_of({root})) <= offset_of({root}) + v_i)) //BOUND"]
    for j, kind, val in writes:
        h += store(root, f"offset_of({root}) + v_i", j, kind, val)
    h += ["    v_i := v_i + 1", f"    assert !(perm(lvloc(block_of({root})).lv) < kl_0) //LIVE"]
    h += place_asserts(root, st, rng) + [fr("FRAME back") for fr in frames] + ["  }"] + list(after) + ["}", ""]
    pre = alloc("alloc_arr_P", st) if glob is None else start_g(glob)
    emit(name, expect, comment, pre + h)


SA = "((0 <= v_i) && (v_i <= 3))"


def after_read(root, i, j, kind, expr):
    v, d = FLD[kind][0], FLD[kind][1]
    t = lf(root, f"offset_of({root}) + {i}", j)
    return [f"  assert {t}.{d} //USEFLAG", f"  assert {t}.{v} {expr} //USE"]


def local_family():
    def mk(root, hi, c, q="q0"):
        D = D_array(root, 3)
        fr, bl, fl = rows(root, hi, 0, "int", D, S_=SA, bound=True)
        return fr, bl, fl

    root = "v_v"

    def cl(hi, body):
        rdx = rd(root, "q0", 0, "int", BND(root, "q0"))
        return qf(root, hi, [(0, "int")], body(rdx))

    iv_ = iv(root, "q0")
    fr, bl, fl = mk(root, "v_i", 0)
    init_x = [(i, 0, "int", str(i)) for i in range(3)]
    eqk = lambda r: f"{r} == {iv_}"
    use = after_read(root, 1, 0, "int", "== 1")
    for name, expect, comment, writes, start in (
            ("l_fill", "verified", "local array: fill v[i].x = i, invariant v[k].x == k below i; the flag row under the bound; the read after the loop", [(0, "int", "v_i")], "0"),
            ("l_fill_wrong", "errors 1", "twin: the body writes 0 (preserved)", [(0, "int", "0")], "0"),
            ("l_fill_unwritten", "errors 2", "twin: the body writes y only: flag row and clause at the back edge (0061 item 9: two)", [(1, "long", "1")], "0"),
            ("l_fill_entry", "errors 1", "twin: i starts at 1, v[0] never written (entry)", [(0, "int", "v_i")], "1")):
        array_loop(name, expect, comment, writes, [fr], [bl, fl], cl("v_i", eqk), after=use, start=start)
    # past the array: all x initialized, a loop that writes nothing, clause over k < 4
    nonneg = lambda r: f"{r} >= 0"
    fr4, bl4, fl4 = mk(root, "4", 0)
    body = cl("4", nonneg)
    base = dict(init=init_x, after=())

    def past(name, expect, comment, frames, rowl, clause=body, row_n=3):
        array_loop(name, expect, comment, [], frames, rowl, clause, init=init_x, kept=(0, 1))

    past("l_past_fail", "errors 4", "twin: count 4 on an array of 3: frame entry and back, bound line entry and back", [fr4], [bl4, fl4])
    past("l_past_nobound", "errors 2", "PLANTED: bound lines dropped: the framing rows still reject", [fr4], [fl4])
    past("l_past_noframe", "errors 2", "PLANTED: framing rows dropped: the bound lines still reject", [], [bl4, fl4])
    past("l_past_neither", "verified", "PLANTED: framing rows and bound lines dropped: the wrong program VERIFIES (dummy read)", [], [fl4])

    # flags: clause true for any value
    xx = lambda r: f"{r} == {r}"
    body_w = [(1, "long", "1")]
    fr_, bl_, fl_ = mk(root, "v_i", 0)
    _, _, fl_narrow = rows(root, "v_i", 0, "int", D_array(root, 3), S_=SA, bound=True, hi_flag="(v_i - 1)")
    _, _, fl_sib = rows(root, "v_i", 1, "long", D_array(root, 3), S_=SA, bound=True)

    def flags(name, expect, comment, rowl, writes=body_w):
        array_loop(name, expect, comment, writes, [fr_], rowl, cl("v_i", xx))

    flags("l_flag_right", "errors 1", "x never written, clause x == x: only the flag row can reject", [bl_, fl_])
    flags("l_flag_dropped", "verified", "PLANTED: flag row dropped: the wrong program VERIFIES", [bl_])
    flags("l_flag_sibling", "verified", "PLANTED: flag row over the sibling leaf y (written): VERIFIES", [bl_, fl_sib])
    flags("l_flag_narrow", "errors 1", "PLANTED: flag row narrowed by one element; x never written at all: still rejected at the back edge (i = 2)", [bl_, fl_narrow])
    # narrowed by one, x written except the last element
    array_loop("l_flag_narrow_last", "verified", "PLANTED: flag row below i - 1; x written for i < 2, y for i == 2 (the last element unwritten): predicted VERIFIES",
               [(1, "long", "1")], [fr_], [bl_, fl_narrow], cl("v_i", xx), init=[(0, 0, "int", "0"), (1, 0, "int", "0")], bound_="3")
    array_loop("l_flag_narrow_right", "errors 1", "the same program with the exact flag row: rejected", [(1, "long", "1")], [fr_], [bl_, fl_],
               cl("v_i", xx), init=[(0, 0, "int", "0"), (1, 0, "int", "0")], bound_="3")


def global_family():
    root = "ga_g"
    D = D_array(root, 3)
    fr, bl, fl = rows(root, "v_i", 0, "int", D, S_=SA, bound=True)
    iv_ = iv(root, "q0")
    cl = lambda hi, val: qf(root, hi, [(0, "int")], f"{rd(root, 'q0', 0, 'int', BND(root, 'q0'))} == {val}")
    vals = [(1, 2), (2, 4), (0, 0)]
    use = after_read(root, 2, 0, "int", "== 7")
    for name, expect, comment, writes in (
            ("gl_fill", "verified", "global array of structures: fill x = 7, invariant x == 7 below i", [(0, "int", "7")]),
            ("gl_fill_wrong", "errors 1", "twin: the body writes 8", [(0, "int", "8")])):
        array_loop(name, expect, comment, writes, [fr], [bl, fl], cl("v_i", "7"), glob=vals, after=use)
    fr3, bl3, fl3 = rows(root, "3", 0, "int", D, S_=SA, bound=True)
    array_loop("gl_entry", "errors 1", "twin: invariant x == 1 over all three; initial values 1, 2, 0 (entry)", [], [fr3], [bl3, fl3],
               cl("3", "1"), glob=vals, kept=(0, 1))


# ============================================================================================ checks
def check_reach(x, hi):
    return f"({ty(x, 'q0')} && (!{NG(iv(x, 'q0'), hi)}))"


def check_rows(x, hi, j, kind, pointer=None, drop=()):
    v, d = FLD[kind][0], FLD[kind][1]
    t = lf(x, "q0", j)
    reach = check_reach(x, hi)
    r = []
    if pointer is None and "bound" not in drop:
        r.append(f"  assert forall q0: Int :: {{ {t} }} {reach} ==> (!((q0 < 0) || (len(block_of({x})) <= q0))) //BOUND{j}")
    if "marked" not in drop:
        r += [f"  assert forall q0: Int :: {{ {t} }} {reach} ==> acc({t}.{v}, wildcard) //MARKEDv{j}",
              f"  assert forall q0: Int :: {{ {t} }} {reach} ==> acc({t}.{d}, wildcard) //MARKEDd{j}"]
    if "flag" not in drop:
        r.append(f"  assert forall q0: Int :: {{ {t} }} {reach} ==> {t}.{d} //FLAG{j}")
    return r


def check_line(x, hi, leaves, body):
    trig = " ".join("{ " + lf(x, "q0", j) + " }" for j, _ in leaves)
    return f"  assert forall q0: Int :: {trig} {ty(x, 'q0')} ==> " + cm(NG(iv(x, "q0"), hi) + " || " + cm(body)) + " //CHECK"


def direct(x, j, kind):
    return f"{lf(x, 'q0', j)}.{FLD[kind][0]}"


def check_method(name, expect, comment, st, writes, rows_, line):
    h = [f"method {name}()", "{", "  var v_v: Ref", "  var tw: Ref", "  v_v := alloc_arr_Q(3)"]
    for i, j, kind, val in writes:
        h += [f"  tw := {lf('v_v', f'offset_of(v_v) + {i}', j)}", f"  tw.{FLD[kind][0]} := {val}", f"  tw.{FLD[kind][1]} := true"]
    h += rows_ + [line, "}", ""]
    emit(name, expect, comment, alloc("alloc_arr_Q", st) + h)


def check_family():
    x = "v_v"
    # two int leaves, x <= y
    w = [(i, 0, "int", str(i)) for i in range(3)] + [(i, 1, "int", str(i + 1)) for i in range(3)]
    two = [(0, "int"), (1, "int")]
    body = f"{direct(x, 0, 'int')} <= {direct(x, 1, 'int')}"
    base = check_rows(x, "3", 0, "int") + check_rows(x, "3", 1, "int")
    check_method("c_local", "verified", "check over a local array: per leaf bound, marked, flag; two leaves x <= y", I2, w, base, check_line(x, "3", two, body))
    check_method("c_local_value_fail", "errors 1", "twin: v[1].y = 0 < v[1].x", I2, [t if not (t[0] == 1 and t[1] == 1) else (1, 1, "int", "0") for t in w], base, check_line(x, "3", two, body))
    check_method("c_local_unwritten_fail", "errors 1", "twin: v[1].y unwritten", I2, [t for t in w if not (t[0] == 1 and t[1] == 1)], base, check_line(x, "3", two, body))
    past_rows = check_rows(x, "4", 0, "int")
    pbody = f"{direct(x, 0, 'int')} >= 0"
    one = [(0, "int")]
    check_method("c_past_fail", "errors 1", "twin: count 4 on an array of 3: the bound row", I2, w, past_rows, check_line(x, "4", one, pbody))
    check_method("c_past_nobound", "errors 1", "PLANTED: bound row dropped: the marked rows (no permission for v[3]) reject", I2, w,
                 check_rows(x, "4", 0, "int", drop=("bound",)), check_line(x, "4", one, pbody))
    check_method("c_past_noboundmarked", "errors 1", "PLANTED: bound and marked rows dropped: the flag row's own read (Silicon) rejects", I2, w,
                 check_rows(x, "4", 0, "int", drop=("bound", "marked")), check_line(x, "4", one, pbody))
    check_method("c_past_noboundmarkedflag", "errors 1", "PLANTED: bound, marked and flag rows dropped: the fact's own read rejects (a check reads the heap directly)",
                 I2, w, check_rows(x, "4", 0, "int", drop=("bound", "marked", "flag")), check_line(x, "4", one, pbody))
    xx = f"{direct(x, 0, 'int')} == {direct(x, 0, 'int')}"
    wu = [t for t in w if not (t[0] == 1 and t[1] == 0)]
    check_method("c_flag_right", "errors 1", "v[1].x unwritten, check x == x: only the flag row can reject", I2, wu, check_rows(x, "3", 0, "int"), check_line(x, "3", one, xx))
    check_method("c_flag_dropped", "verified", "PLANTED: flag row dropped: the wrong program VERIFIES", I2, wu, check_rows(x, "3", 0, "int", drop=("flag",)), check_line(x, "3", one, xx))
    check_method("c_flag_sibling", "verified", "PLANTED: the x flag row over y's d (y written): VERIFIES", I2, wu,
                 [r.replace(f"==> {lf(x, 'q0', 0)}.d_int //FLAG0", f"==> {lf(x, 'q0', 1)}.d_int //FLAG0") for r in check_rows(x, "3", 0, "int")],
                 check_line(x, "3", one, xx))
    # the guard limit: !used || v >= 0 with v unwritten where not used
    used = direct(x, 0, "bool")
    v = direct(x, 1, "int")
    gbody = f"{cm('!' + used)} || {cm(v + ' >= 0')}"
    gl = [(0, "bool"), (1, "int")]
    wq = [(0, 0, "bool", "true"), (0, 1, "int", "3"), (1, 0, "bool", "false"), (2, 0, "bool", "true"), (2, 1, "int", "1")]
    rows_ = check_rows(x, "3", 0, "bool") + check_rows(x, "3", 1, "int")
    check_method("c_guard_limit", "errors 1", "item 1's limit: v[1] not used and unwritten: the flag row of v fails (false alarm, pinned)", Q, wq, rows_, check_line(x, "3", gl, gbody))
    narrowed = check_rows(x, "3", 0, "bool") + [r.replace(f"==> {lf(x, 'q0', 1)}.d_int //FLAG1", f"==> ((!{used}) || {lf(x, 'q0', 1)}.d_int) //FLAG1") for r in check_rows(x, "3", 1, "int")]
    check_method("c_guard_narrowed", "verified", "the flag row narrowed by the guard (not the lowering's form): the same program verifies", Q, wq, narrowed, check_line(x, "3", gl, gbody))
    wq2 = wq + [(1, 1, "int", "(-7)")]
    check_method("c_guard_written", "verified", "control: v written everywhere (v[1] = -7 where unused): verifies", Q, wq2, rows_, check_line(x, "3", gl, gbody))
    wq3 = [t if t != (2, 1, "int", "1") else (2, 1, "int", "(-1)") for t in wq2]
    check_method("c_guard_written_fail", "errors 1", "twin: v[2] = -1 where used", Q, wq3, rows_, check_line(x, "3", gl, gbody))


def check_range_family():
    x = "v_p"
    D = D_range("p_p", "p_n")
    two = [(0, "int"), (1, "int")]
    req = qf("p_p", "p_n", two, f"{rd('p_p', 'q0', 0, 'int', D(elem('p_p', 'q0')))} >= 0",
             trig="{ " + lf("p_p", "q0", 0) + " }")

    def one(name, expect, comment, requires, hi="v_n", drop=()):
        h = ["method " + name + "(p_p: Ref, p_n: Int)", f"  requires ({LO} <= p_n) && (p_n <= {HI})"]
        h += shape("requires", "p_p", "p_n") + atoms("requires", I2, "p_p", "p_n") + ["  requires acc(lvloc(block_of(p_p)).lv)"]
        h += [f"  requires {r}" for r in requires]
        t = lf(x, "q0", 0)
        reach = check_reach(x, hi)
        b = ["{", "  var v_p: Ref", "  var v_n: Int", "  var kq: Perm", "  v_p := p_p", "  v_n := p_n",
             f"  assert forall q0: Int :: {{ {t} }} {reach} ==> (v_p != null) //NULL",
             "  kq := perm(lvloc(block_of(v_p)).lv)", f"  assert forall q0: Int :: {{ {t} }} {reach} ==> (kq > none) //LIVE"]
        for j, kind in two:
            b += check_rows(x, hi, j, kind, pointer="p", drop=drop)
        body = f"{direct(x, 0, 'int')} >= 0"
        b += [check_line(x, hi, [(0, 'int')], body), "}", ""]
        emit(name, expect, comment, h + b)

    one("cr_range", "verified", "check over a parameter's range: null, liveness, marked and flag per leaf, then x >= 0", [req])
    one("cr_range_nofact", "errors 1", "twin: no quantified requires: the check fails", [])
    one("cr_range_past", "errors 1", "twin: count v_n + 1", [req], hi="(v_n + 1)")


# ============================================================================================ A2: old of a member in a loop invariant
def old_family():
    st = I2
    D = D_range("p_p", "p_n")
    E = elem("v_p", "q0")
    cur = rd("v_p", "q0", 1, "int", D(E))
    old = f"old({cur})"
    t = lf("v_p", "q0", 1)
    fr_cur, _, fl_cur = rows("v_p", "v_n", 1, "int", D, S_=S0)
    fr_old = lambda tag: fr_cur(tag + " OLD")
    _, _, fl_old_raw = rows("v_p", "v_n", 1, "int", D, S_=S0, tag="OLD")
    fl_old = fl_old_raw.replace(f"? {t}.d_int : false))", f"? {t}.d_int : false)) ").replace("==> (" + D(E) + f" ? {t}.d_int : false)",
                                                                                        "==> old(" + D(E) + f" ? {t}.d_int : false)")
    cl = qf("v_p", "v_n", [(1, "int")], f"{cur} == {old}")
    E2 = elem("p_p", "q0")
    ens = qf("p_p", "p_n", [(1, "int")], f"{rd('p_p', 'q0', 1, 'int', D(E2))} == old({rd('p_p', 'q0', 1, 'int', D(E2))})")

    for name, expect, comment, writes in (
            ("o_keep", "verified", "A2: the loop writes .x (int, same field: no automatic kept conjunct for .y); p[k].y == old(p[k].y)", [(0, "int", "1")]),
            ("o_keep_fail", "errors 1", "twin: the loop writes .y = 7 too", [(0, "int", "1"), (1, "int", "7")])):
        range_loop(name, expect, comment, st, writes, (), [fr_cur, fr_old], [fl_cur, fl_old], cl, ensures=(ens,))
    # the same claim with no requirement of the old framing row: planted drop
    range_loop("o_keep_noold", "verified", "PLANTED: the OLDFRAME rows dropped (a parameter range: requires frames the entry read anyway): no effect", st,
               [(0, "int", "1")], (), [fr_cur], [fl_cur, fl_old], cl, ensures=(ens,))
    # requires holds x only (cell atom); y current and entry read
    cell = [
        "  requires (p_p != null) && (p_p == loc(block_of(p_p), offset_of(p_p))) && (0 <= offset_of(p_p)) && (offset_of(p_p) < len(block_of(p_p)))",
        "  requires (len(member(p_p, 0)) == 1) && (len(member(p_p, 1)) == 1)", "  requires 0 <= p_n",
        "  requires acc(loc(member(p_p, 0), 0).v_int) && acc(loc(member(p_p, 0), 0).d_int) && loc(member(p_p, 0), 0).d_int"]
    xp = ["    invariant acc(loc(member(p_p, 0), 0).v_int) && acc(loc(member(p_p, 0), 0).d_int) //PL",
          "    invariant (old[lh_0](loc(member(p_p, 0), 0).d_int)) ==> loc(member(p_p, 0), 0).d_int //PL"]
    for name, expect, comment, Dk in (
            ("o_sib_right", "errors 3", "owns(p->x) only: the y rows (current and entry) have no site: permission (entry x2, back x1 predicted)", D_none()),
            ("o_sib_planted", "errors 1", "PLANTED: y rows and chains test against x's cell site (same slot): predicted Silicon's own permission error", D_cell("p_p"))):
        cur2 = rd("v_p", "q0", 1, "int", Dk(E))
        fr2, _, fl2 = rows("v_p", "1", 1, "int", Dk, S_=S0)
        cl2 = qf("v_p", "1", [(1, "int")], f"{cur2} == old({cur2})")
        range_loop(name, expect, comment, st, [], (), [fr2, lambda tag, f=fr2: f(tag + " OLD")], [fl2], cl2, cell_places=cell, extra_places=xp)
    # a parameter the function assigns: v_p := p + 1 before the loop
    for name, expect, comment, ov in (
            ("o_assigned_current", "verified", "assigned parameter (refused today): the old chain over the body copy v_p reads the entry value AT THE CURRENT ADDRESS: verifies",
             "v_p"),
            ("o_assigned_formal", "errors 1", "the old chain over the formal p_p (the ensures meaning, p[k] of the entry p): v_p[k] is p[k+1]: rejected",
             "p_p")):
        E_cur = elem("v_p", "q0")
        cur3 = rd("v_p", "q0", 1, "int", D(E_cur))
        if ov == "v_p":
            oldr = f"old({cur3})"
        else:
            oe = f"loc(block_of(p_p), offset_of(p_p) + (q0 - offset_of(v_p)))"
            oldr = f"old({D(oe)} ? loc(member({oe}, 1), 0).v_int : 0)"
        hi = "(v_n - 1)"
        fr3, _, fl3 = rows("v_p", hi, 1, "int", D, S_=S0)
        cl3 = qf("v_p", hi, [(1, "int")], f"{cur3} == {oldr}")
        range_loop(name, expect, comment, st, [], (0, 1), [fr3], [fl3], cl3, start="0", n_guard="p_n",
                   pre_extra=["  v_p := loc(block_of(p_p), offset_of(p_p) + 1)"], requires=["1 <= p_n"])


fill_family(); past_family(); cell_family(); type_family(); guard_family(); sorted_family()
local_family(); global_family(); check_family(); check_range_family(); old_family()
print(len([f for f in os.listdir(OUT) if f.endswith(".vpr")]), "fixtures")
