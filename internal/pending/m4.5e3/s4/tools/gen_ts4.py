#!/usr/bin/env python3
"""T-S of M4.5e3 session 4 (mutator-ts): hand-built Viper for Parts F3 (global array) and F2 (member array) of record 0082,
rows spelled as the lowering writes them at abeeeb3ef8 (proxy/px.vpr, proxy/px2.vpr, vpr/c_pa_own.vpr).  Not emitted by the
tool, not linted; no inhale or assume.  usage: gen_ts4.py <out dir>.  Each fixture's header says the expected outcome
BEFORE any run; a row that must fail ends in `//TAG`."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = sys.argv[1]
os.makedirs(OUT, exist_ok=True)
PX = open(os.path.join(HERE, "proxy/px.vpr")).read()
PRE = PX[PX.index("// the memory model"):PX.index("// C/C++ function `f_owns`")]
PRE = PRE.replace("  function lvloc(b: Block): Ref\n",
                  "  function lvloc(b: Block): Ref\n  unique function GB_g__0(): Block\n  unique function GB_gv__1(): Block\n")
PX2 = open(os.path.join(HERE, "proxy/px2.vpr")).read()
FIRSTQ = PX2[PX2.index("function pf_firstq__0("):PX2.index("// C/C++ function `f_app`")]

LO, HI = "(-2147483648)", "2147483647"
G, GV = "GB_g__0()", "GB_gv__1()"
M = "member(p_p__0, 0)"    # p->a
MQ = "member(p_q__0, 0)"   # q->a
RNG = lambda i: f"(({LO} <= {i}) && ({i} <= {HI}))"


# ---- the frames ----
def fr_g(q):
    l = f"loc({G}, {q})"
    return f"(((block_of({l}) == {G}) && (0 <= offset_of({l}))) && (offset_of({l}) < 4))"


def fr_m(q, blk=M):
    l = f"loc({blk}, {q})"
    s = f"loc({blk}, 0)"
    return f"(((block_of({l}) == block_of({s})) && (offset_of({s}) <= offset_of({l}))) && (offset_of({l}) < (offset_of({s}) + 4)))"


def fr_p(q, n=4, p="p_p__0"):
    l = f"loc(block_of({p}), {q})"
    return f"(((block_of({l}) == block_of({p})) && (offset_of({p}) <= offset_of({l}))) && (offset_of({l}) < (offset_of({p}) + {n})))"


def guard(i, hi):
    """the pure's guard 0 <= i && i < n, in the lowering's int encoding"""
    return f"((((((0 <= {i}) ? 1 : 0) != 0) && (((({i}) < {hi}) ? 1 : 0) != 0)) ? 1 : 0) != 0)"


def nonneg(i, n, read, low=0):
    return f"(((!{guard(i, n)}) ? 1 : 0) != 0) || (({read}) >= {low})"


def uq(trig, idx, body):
    return f"(forall q0: Int :: {{ {trig} }} {RNG(idx)} ==> ({body}))"


# heap reads (method contract mode): the ite chain
def q_g(low=0, n=4):
    return uq(f"loc({G}, q0)", "q0", nonneg("q0", n, f"{fr_g('q0')} ? loc({G}, q0).v_int : 0", low))


def q_m(low=0, n=4, blk=M):
    return uq(f"loc({blk}, q0)", "q0", nonneg("q0", n, f"{fr_m('q0', blk)} ? loc({blk}, q0).v_int : 0", low))


# ghost reads (f__wf): the binder is the slot
def gq(h, st, low=0, n=4, idx="q0"):
    return uq(f"{h}_{st}(q0)", idx, nonneg(idx, n, f"{h}_{st}(q0)", low))


# ---- atoms ----
def atoms_g(kw, amt=None):
    a = f", {amt}" if amt else ""
    f = "forall k: Int :: { loc(" + G + ", k) } ((0 <= k) && (k < 4)) ==> "
    return [f"{kw} {f}acc(loc({G}, k).v_int{a})", f"{kw} {f}acc(loc({G}, k).d_int{a})", f"{kw} {f}loc({G}, k).d_int",
            f"{kw} {f}((({LO} <= loc({G}, k).v_int) && (loc({G}, k).v_int <= {HI})))",
            f"{kw} acc(lvloc({G}).lv{a})"]


def shape_g(kw="requires"):
    return [f"{kw} (len({G}) == 4) && (lvloc({G}) == loc({G}, (-2)))"]


def atoms_m(kw, amt=None, p="p_p__0", parts=("a", "n")):
    a = f", {amt}" if amt else ""
    m = f"member({p}, 0)"
    f = "forall k: Int :: { loc(" + m + ", k) } ((0 <= k) && (k < 4)) ==> "
    r = []
    if "n" in parts:
        n = f"loc(member({p}, 1), 0)"
        r += [f"{kw} acc({n}.v_int{a})", f"{kw} acc({n}.d_int{a})"]
    if "a" in parts:
        r += [f"{kw} {f}acc(loc({m}, k).v_int{a})", f"{kw} {f}acc(loc({m}, k).d_int{a})", f"{kw} {f}loc({m}, k).d_int",
              f"{kw} {f}((({LO} <= loc({m}, k).v_int) && (loc({m}, k).v_int <= {HI})))"]
    r += [f"{kw} acc(lvloc(block_of({p})).lv{a})"]
    return r


def shape_p(p="p_p__0", kw="requires"):
    return [f"{kw} {p} != null",
            f"{kw} ({p} == loc(block_of({p}), offset_of({p}))) && (0 <= offset_of({p})) && (offset_of({p}) < len(block_of({p})))",
            f"{kw} (len(member({p}, 0)) == 4) && (len(member({p}, 1)) == 1)"]


def shape_pi(n=4, p="p_p__0", kw="requires"):
    """an int pointer with a range of n"""
    return [f"{kw} {p} != null",
            f"{kw} ({p} == loc(block_of({p}), offset_of({p}))) && (0 <= offset_of({p})) && (offset_of({p}) <= len(block_of({p})))",
            f"{kw} (offset_of({p}) + {n}) <= len(block_of({p}))"]


def atoms_range(kw, n=4, p="p_p__0", amt=None):
    a = f", {amt}" if amt else ""
    f = f"forall k: Int :: {{ loc(block_of({p}), k) }} ((offset_of({p}) <= k) && (k < (offset_of({p}) + {n}))) ==> "
    return [f"{kw} {f}acc(loc(block_of({p}), k).v_int{a})", f"{kw} {f}acc(loc(block_of({p}), k).d_int{a})",
            f"{kw} {f}loc(block_of({p}), k).d_int",
            f"{kw} {f}((({LO} <= loc(block_of({p}), k).v_int) && (loc(block_of({p}), k).v_int <= {HI})))",
            f"{kw} acc(lvloc(block_of({p})).lv{a})"]


AMT = ["requires (none < amt_0) && (amt_0 < write)"]


def method(name, params, pre, post, body, comment=""):
    return ([f"// {comment}" if comment else "//", f"method {name}({params})"] + ["  " + l for l in pre] +
            ["  " + l for l in post] + ["  decreases", "{"] + ["  " + l for l in body] + ["}", ""])


def wf(name, params, pre, rows):
    return [f"method {name}__wf({params})"] + ["  " + l for l in pre] + ["  decreases", "{"] + ["  " + l for l in rows] + ["}", ""]


def domain(m, funcs):
    return ["// cerastes:domain-ok 0061", f"domain Hvq_{m} {{"] + [f"  function {f}" for f in funcs] + ["}", ""]


def ghosts(m, *keys, sig="(s: Int): Int", states=("pre", "post")):
    return [f"hvq_{m}__{k}_{st}{sig}" for k in keys for st in states]


def H(m, key):
    return f"hvq_{m}__{key}"


def rng_fact(h, st):
    return f"requires forall s: Int :: {{ {h}_{st}(s) }} ({LO} <= {h}_{st}(s)) && ({h}_{st}(s) <= {HI})"


def hv_range(v):
    return f"requires ({LO} <= {v}) && ({v} <= {HI})"


def keep(h, cond="true", n=4, base="0"):
    return (f"requires ({cond}) ==> (forall s: Int :: {{ {h}_post(s) }} {{ {h}_pre(s) }} (({base} <= s) && (s < ({base} + {n}))) ==> "
            f"({h}_post(s) == {h}_pre(s)))")


def div_row(prior, num_expr, tag="DIV"):
    return f"assert ({prior}) ==> (({num_expr}) != 0) //{tag}"


def fq_frame(prior, h, st, frame, idx="q0", n=4):
    return (f"assert ({prior}) ==> (forall q0: Int :: {{ {h}_{st}(q0) }} ({RNG(idx)} && ((0 <= {idx}) && ({idx} < {n}))) ==> {frame}) //FRAME")


FIX = {}


def fx(name, expect, comment, *chunks):
    body = []
    for c in chunks:
        body += c
    FIX[name] = (expect, comment, body)


# ======================= F3: a global array =======================
def g_contract(name, expect, comment, post_low=0, body_write=None, amt=None, ens_extra=None):
    a = "amt_0" if amt else None
    params = "amt_0: Perm" if amt else ""
    pre = (shape_g() + (AMT if amt else []) + atoms_g("requires", a) + [f"requires {q_g()}"])
    post = atoms_g("ensures", a) + [f"ensures {q_g(post_low)}"]
    body = []
    if body_write is not None:
        body += ["var tw: Ref", f"tw := loc({G}, 1)", "assert perm(tw.v_int) == write //PERM", f"tw.v_int := {body_write}",
                 "tw.d_int := true"]
    body += [f"assert {q_g(post_low)} //POST"]
    m = "f_f__1"
    h = H(m, "GB_g__0")
    wpre = shape_g() + (AMT if amt else []) + [rng_fact(h, "pre"), rng_fact(h, "post")]
    if amt:
        wpre += [keep(h)]
    rows = [fq_frame("true", h, "pre", fr_g("q0")), fq_frame(gq(h, "pre"), h, "post", fr_g("q0"))]
    fx(name, expect, comment, domain(m, ghosts(m, "GB_g__0")),
       method(m, params, pre, post, body, "f: cerastes_forall(nonneg, g, 4) in requires and ensures"),
       wf(m, params, wpre, rows))


g_contract("g_own_both", "verified", "F3 owns(g), the clause in requires and ensures, method and f__wf")
g_contract("g_own_both_ens_fail", "errors 1 @ POST", "F3 twin: ensures `>= 1` is not proved by `>= 0`", post_low=1)
g_contract("g_own_write_ok", "verified", "F3: the body writes g[1] := 7; the clause still holds", body_write=7)
g_contract("g_own_write_fail", "errors 1 @ POST", "F3 twin: the body writes g[1] := -1", body_write=-1)
g_contract("g_reads_both", "verified", "F3 reads(g): atoms with amt_0, keep fact (d) over 0 <= s < 4", amt=True)
g_contract("g_reads_both_ens_fail", "errors 1 @ POST", "F3 reads(g) twin: ensures `>= 1`", post_low=1, amt=True)


def g_wf_use(name, expect, comment, amt, obligation, extra_pre=(), use_d=True, bad_interval=None, hv="hv_e0_post"):
    """a later obligation of the contract rests on the quantified requires clause: requires nonneg(g), ensures 100 / (g[2] + 1)"""
    m = "f_f__1"
    h = H(m, "GB_g__0")
    params = ("amt_0: Perm, " if amt else "") + "hv_e0_pre: Int, hv_e0_post: Int"
    wpre = shape_g() + (AMT if amt else []) + [hv_range("hv_e0_pre"), hv_range("hv_e0_post"), rng_fact(h, "pre"), rng_fact(h, "post"),
                                                f"requires {h}_pre(2) == hv_e0_pre", f"requires {h}_post(2) == hv_e0_post"]
    if amt and use_d:
        wpre += [keep(h)]
    wpre += list(extra_pre)
    prior = gq(h, "pre")
    rows = [fq_frame("true", h, "pre", fr_g("q0")), div_row(f"{prior} && true", obligation)]
    fx(name, expect, comment, domain(m, ghosts(m, "GB_g__0")), wf(m, params, wpre, rows))


g_wf_use("g_wf_pre_use", "verified", "F3 f__wf: the clause over the ghost and the tie (b) of g[2] pre; obligation 100 / (g[2]_pre + 1)",
         False, "hv_e0_pre + 1")
g_wf_use("g_wf_pre_use_fail", "errors 1 @ DIV", "F3 twin: 100 / g[2]_pre (g[2] >= 0, not > 0)", False, "hv_e0_pre")
g_wf_use("g_wf_keep_d", "verified", "F3 reads(g): fact (d) carries the pre clause to g[2]_post", True, "hv_e0_post + 1")
g_wf_use("g_wf_keep_d_owns_fail", "errors 1 @ DIV", "F3 owns(g): no (d), g[2]_post is free", False, "hv_e0_post + 1")
g_wf_use("g_wf_keep_d_fail", "errors 1 @ DIV", "F3 reads(g) without fact (d) written: fails", True, "hv_e0_post + 1", use_d=False)


def g_caller(name, expect, comment, vals):
    m = "caller__9"
    pre = shape_g() + atoms_g("requires")
    body = ["var tw: Ref", "var kq: Perm"]
    for i, v in enumerate(vals):
        body += [f"tw := loc({G}, {i})", f"tw.v_int := {v}", "tw.d_int := true"]
    body += [f"assert {q_g()} //PRE", "f_callee__2()", f"assert {q_g()} //POST"]
    callee = method("f_callee__2", "", shape_g() + atoms_g("requires") + [f"requires {q_g()}"],
                    atoms_g("ensures") + [f"ensures {q_g()}"], [f"assert {q_g()} //CPOST"], "the callee")
    fx(name, expect, comment, callee, method(m, "", pre, [], body, "a caller that holds g and establishes the clause"))


g_caller("g_caller", "verified", "F3: a caller establishes the clause", (1, 2, 3, 4))
g_caller("g_caller_fail", "errors 1 @ PRE", "F3 twin: one element is -1", (1, -1, 3, 4))


def g_formal_on_block(name, expect, comment, low, wf_too):
    """p == g: a fact about g used through a formal of the same block (method mode: heap; f__wf: ghosts, no fact (c))"""
    pre = shape_g() + atoms_g("requires") + [f"requires p_p__0 == loc({G}, 0)", f"requires {q_g()}"]
    read = f"(((block_of(loc(block_of(p_p__0), offset_of(p_p__0) + 1)) == block_of(loc({G}, 0))) && (offset_of(loc({G}, 0)) <= offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + 1)))) && (offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + 1)) < (offset_of(loc({G}, 0)) + 4)) ? loc(block_of(p_p__0), offset_of(p_p__0) + 1).v_int : 0)"
    post = atoms_g("ensures") + [f"ensures {read} >= {low}"]
    body = [f"assert {read} >= {low} //POST"]
    chunks = [method("f_f__1", "p_p__0: Ref", pre, post, body, "p == g; ensures p[1] >= low")]
    if wf_too:
        m = "f_g__2"
        h, hp = H(m, "GB_g__0"), H(m, "p_p__0")
        wpre = shape_g() + [f"requires p_p__0 == loc({G}, 0)", rng_fact(h, "pre"), rng_fact(hp, "pre"), hv_range("hv_e0_pre"),
                            f"requires {hp}_pre(offset_of(p_p__0) + 1) == hv_e0_pre"]
        rows = [div_row(gq(h, "pre") + " && true", "hv_e0_pre + 1")]
        chunks += [domain(m, ghosts(m, "GB_g__0", "p_p__0", states=("pre",))), wf(m, "p_p__0: Ref, hv_e0_pre: Int", wpre, rows)]
    fx(name, expect, comment, *chunks)


g_formal_on_block("g_formal_method", "verified", "F3: the fact over g used through p == g, method mode (the heap joins them)", 0, False)
g_formal_method_fail = g_formal_on_block("g_formal_method_fail", "errors 1 @ POST", "F3 twin: ensures p[1] >= 1", 1, False)
g_formal_on_block("g_formal_wf_limit", "errors 1 @ DIV",
                  "F3: the same in f__wf: no fact (c) between a global and a formal: a false alarm (fail closed)", 0, True)


def g_old(name, expect, comment, write=None, amt=False):
    a = "amt_0" if amt else None
    params = "amt_0: Perm" if amt else ""
    rd = f"({fr_g('q0')} ? loc({G}, q0).v_int : 0)"
    cl = uq(f"loc({G}, q0)", "q0", f"((!{guard('q0', 4)}) || ({rd} == old({rd})))")
    pre = shape_g() + (AMT if amt else []) + atoms_g("requires", a)
    post = atoms_g("ensures", a) + [f"ensures {cl}"]
    body = []
    if write is not None:
        body += ["var tw: Ref", f"tw := loc({G}, 2)", f"tw.v_int := {write}"]
    body += [f"assert {cl} //POST"]
    fx(name, expect, comment, method("f_f__1", params, pre, post, body, "ensures forall i: g[i] == cerastes_old(g[i])"))


g_old("g_old_nochange", "verified", "F3 old: ensures g[i] == old(g[i]), nothing written")
g_old("g_old_write_fail", "errors 1 @ POST", "F3 old twin: the body writes g[2]", write="loc(GB_g__0(), 2).v_int + 1")


def g_wf_old(name, expect, comment, obligation, amt=True):
    """f__wf with both states: requires reads(g) forall(nonneg, g, 4); ensures 100 / (old(g[1]) + 1)"""
    m = "f_f__1"
    h = H(m, "GB_g__0")
    params = ("amt_0: Perm, " if amt else "") + "hv_e0_pre: Int, hv_e0_post: Int"
    wpre = shape_g() + (AMT if amt else []) + [hv_range("hv_e0_pre"), hv_range("hv_e0_post"), rng_fact(h, "pre"), rng_fact(h, "post"),
                                                f"requires {h}_pre(1) == hv_e0_pre", f"requires {h}_post(1) == hv_e0_post"]
    if amt:
        wpre += [keep(h)]
    rows = [div_row(gq(h, "pre") + " && true", obligation)]
    fx(name, expect, comment, domain(m, ghosts(m, "GB_g__0")), wf(m, params, wpre, rows))


g_wf_old("g_wf_old", "verified", "F3 old in f__wf: old(g[1]) is the pre ghost", "hv_e0_pre + 1")
g_wf_old("g_wf_old_fail", "errors 1 @ DIV", "F3 old twin", "hv_e0_pre - 1")


# global array of structures with a leaf
def gv_leaf(q):
    return f"loc(member(loc({GV}, {q}), 0), 0)"


def gv_clause(low, n=3):
    fr = f"(((block_of(loc({GV}, q0)) == {GV}) && (0 <= offset_of(loc({GV}, q0)))) && (offset_of(loc({GV}, q0)) < 3))"
    return uq(gv_leaf("q0"), "q0", nonneg("q0", n, f"{fr} ? {gv_leaf('q0')}.v_int : 0", low))


def gv_shape():
    return [f"requires (len({GV}) == 3) && (lvloc({GV}) == loc({GV}, (-2)))",
            "requires forall k: Int :: { loc(" + GV + ", k) } ((0 <= k) && (k < 3)) ==> ((len(member(loc(" + GV + ", k), 0)) == 1) && (len(member(loc(" + GV + ", k), 1)) == 1))"]


def gv_atoms(kw, amt=None):
    a = f", {amt}" if amt else ""
    r = []
    for j in (0, 1):
        t = f"loc(member(loc({GV}, k), {j}), 0)"
        f = f"forall k: Int :: {{ {t} }} ((0 <= k) && (k < 3)) ==> "
        r += [f"{kw} {f}acc({t}.v_int{a})", f"{kw} {f}acc({t}.d_int{a})", f"{kw} {f}{t}.d_int",
              f"{kw} {f}((({LO} <= {t}.v_int) && ({t}.v_int <= {HI})))"]
    return r + [f"{kw} acc(lvloc({GV}).lv{a})"]


def gv_contract(name, expect, comment, low=0, amt=False, write=None):
    a = "amt_0" if amt else None
    params = "amt_0: Perm" if amt else ""
    pre = gv_shape() + (AMT if amt else []) + gv_atoms("requires", a) + [f"requires {gv_clause(0)}"]
    post = gv_atoms("ensures", a) + [f"ensures {gv_clause(low)}"]
    body = []
    if write is not None:
        body += ["var tw: Ref", f"tw := {gv_leaf(1)}", f"tw.v_int := {write}"]
    body += [f"assert {gv_clause(low)} //POST"]
    m = "f_f__1"
    h = H(m, "GB_gv__1_m0")
    fr = f"(((block_of(loc({GV}, q0)) == {GV}) && (0 <= offset_of(loc({GV}, q0)))) && (offset_of(loc({GV}, q0)) < 3))"
    wpre = gv_shape() + (AMT if amt else []) + [rng_fact(h, "pre"), rng_fact(h, "post")] + ([keep(h, n=3)] if amt else [])
    rows = [fq_frame("true", h, "pre", fr, n=3), fq_frame(gq(h, "pre", n=3), h, "post", fr, n=3)]
    fx(name, expect, comment, domain(m, ghosts(m, "GB_gv__1_m0")), method(m, params, pre, post, body, "gv[i].x >= 0"), wf(m, params, wpre, rows))


gv_contract("gv_leaf_own", "verified", "F3 leaf over a global array of structures, owns(gv)")
gv_contract("gv_leaf_own_fail", "errors 1 @ POST", "F3 leaf twin: ensures `>= 1`", low=1)
gv_contract("gv_leaf_reads", "verified", "F3 leaf, reads(gv), keep fact (d) per leaf over 0 <= s < 3", amt=True)
gv_contract("gv_leaf_reads_fail", "errors 1 @ POST", "F3 leaf reads twin: ensures `>= 1`", low=1, amt=True)
gv_contract("gv_leaf_write_fail", "errors 1 @ POST", "F3 leaf twin: the body writes gv[1].x := -1", write=-1)


# ======================= F2: a member array =======================
def m_contract(name, expect, comment, low=0, amt=False, write=None):
    a = "amt_0" if amt else None
    params = "p_p__0: Ref" + (", amt_0: Perm" if amt else "")
    pre = shape_p() + (AMT if amt else []) + atoms_m("requires", a) + [f"requires {q_m()}"]
    post = atoms_m("ensures", a) + [f"ensures {q_m(low)}"]
    body = []
    if write is not None:
        body += ["var tw: Ref", f"tw := loc({M}, 1)", "assert perm(tw.v_int) == write //PERM", f"tw.v_int := {write}"]
    body += [f"assert {q_m(low)} //POST"]
    m = "f_f__1"
    h = H(m, "p_p__0_r0")
    wpre = shape_p() + (AMT if amt else []) + [rng_fact(h, "pre"), rng_fact(h, "post")] + ([keep(h)] if amt else [])
    rows = [fq_frame("true", h, "pre", fr_m("q0")), fq_frame(gq(h, "pre"), h, "post", fr_m("q0"))]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0")),
       method(m, params, pre, post, body, "cerastes_forall(nonneg, p->a, 4)"), wf(m, params, wpre, rows))


m_contract("m_own_both", "verified", "F2 owns(*p): p->a in requires and ensures, method and f__wf")
m_contract("m_own_both_ens_fail", "errors 1 @ POST", "F2 twin: ensures `>= 1`", low=1)
m_contract("m_own_write_ok", "verified", "F2: the body writes p->a[1] := 7", write=7)
m_contract("m_own_write_fail", "errors 1 @ POST", "F2 twin: the body writes p->a[1] := -1", write=-1)
m_contract("m_reads_both", "verified", "F2 reads(*p): amt_0, fact (d) for the member root over 0 <= s < 4 (cell atom)", amt=True)
m_contract("m_reads_both_fail", "errors 1 @ POST", "F2 reads twin: ensures `>= 1`", low=1, amt=True)


def m_wf_use(name, expect, comment, amt, obligation, use_d=True, extra_pre=()):
    m = "f_f__1"
    h = H(m, "p_p__0_r0")
    params = "p_p__0: Ref" + (", amt_0: Perm" if amt else "") + ", hv_e0_pre: Int, hv_e0_post: Int"
    wpre = shape_p() + (AMT if amt else []) + [hv_range("hv_e0_pre"), hv_range("hv_e0_post"), rng_fact(h, "pre"), rng_fact(h, "post"),
                                                f"requires {h}_pre(2) == hv_e0_pre", f"requires {h}_post(2) == hv_e0_post"]
    if amt and use_d:
        wpre += [keep(h)]
    wpre += list(extra_pre)
    rows = [fq_frame("true", h, "pre", fr_m("q0")), div_row(gq(h, "pre") + " && true", obligation)]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0")), wf(m, params, wpre, rows))


m_wf_use("m_wf_pre_use", "verified", "F2 f__wf: fact (b) ties p->a[2] (root path r0); 100 / (p->a[2] + 1)", False, "hv_e0_pre + 1")
m_wf_use("m_wf_pre_use_fail", "errors 1 @ DIV", "F2 twin: 100 / p->a[2]", False, "hv_e0_pre")
m_wf_use("m_wf_keep_d", "verified", "F2 reads(*p): (d) for the member root from the cell atom", True, "hv_e0_post + 1")
m_wf_use("m_wf_keep_d_owns_fail", "errors 1 @ DIV", "F2 owns(*p): no (d)", False, "hv_e0_post + 1")
m_wf_use("m_wf_keep_d_fail", "errors 1 @ DIV", "F2 reads(*p) without (d) written", True, "hv_e0_post + 1", use_d=False)


# ---- a member place in a loop invariant (a fill of p->a) and of a local structure's s.a; a check; the bound row ----
def places(blk, lbl="lh_0"):
    f = f"forall k: Int :: {{ loc({blk}, k) }} ((0 <= k) && (k < 4)) ==> "
    g = f"forall k: Int :: {{ loc({blk}, k) }} (((0 <= k) && (k < 4)) && old[{lbl}](loc({blk}, k).d_int)) ==> "
    h = f"forall k: Int :: {{ loc({blk}, k) }} (((0 <= k) && (k < 4)) && loc({blk}, k).d_int) ==> "
    return ([f"invariant {f}acc(loc({blk}, k).v_int)", f"invariant {f}acc(loc({blk}, k).d_int)", f"invariant {g}loc({blk}, k).d_int",
             f"invariant {h}((({LO} <= loc({blk}, k).v_int) && (loc({blk}, k).v_int <= {HI})))"])


def loop_frame(prior, blk, hi):
    return (f"assert ({prior}) ==> (forall q0: Int :: {{ loc({blk}, q0) }} ({RNG('q0')} && ((0 <= q0) && (q0 < {hi}))) ==> "
            f"(((block_of(loc({blk}, q0)) == block_of(loc({blk}, 0))) && (offset_of(loc({blk}, 0)) <= offset_of(loc({blk}, q0)))) && "
            f"(offset_of(loc({blk}, q0)) < (offset_of(loc({blk}, 0)) + 4)))) //FRAME")


def bound_line(prior, blk, hi):
    return (f"invariant ({prior}) ==> (forall q0: Int :: {{ loc({blk}, q0) }} ({RNG('q0')} && ((0 <= q0) && (q0 < {hi}))) ==> "
            f"(!((q0 < 0) || (len({blk}) <= q0)))) //BOUND")


def flag_line(prior, blk, hi):
    return (f"invariant ({prior}) ==> (forall q0: Int :: {{ loc({blk}, q0) }} ({RNG('q0')} && (((0 <= q0) && (q0 < {hi})) && (!((q0 < 0) || (len({blk}) <= q0))))) ==> "
            f"loc({blk}, q0).d_int) //FLAG")


def user_line(prior, blk, hi, low):
    rd = f"(((!((q0 < 0) || (len({blk}) <= q0))) ? loc({blk}, q0).v_int : 0))"
    return f"invariant ({prior}) ==> {uq(f'loc({blk}, q0)', 'q0', nonneg('q0', hi, rd, low))} //USER"


A = "(0 <= v_i__1) && (v_i__1 <= 4)"


def m_loop(name, expect, comment, local, val, low=0, hi="v_i__1", post_low=None, prologue=False):
    blk = "member(v_s__0, 0)" if local else "member(v_p__0, 0)"
    pre = [] if local else shape_p() + atoms_m("requires")
    post = [] if local else atoms_m("ensures")
    body = ["var v_i__1: Int", "var tw: Ref", "var kq: Perm"]
    if local:
        body = ["var v_s__0: Ref"] + body
        body += ["v_s__0 := alloc_struct_S()"]
    else:
        body = ["var v_p__0: Ref"] + body + ["v_p__0 := p_p__0"]
    if prologue:
        body += [f"tw := loc({blk}, {i})\n  tw.v_int := 1\n  tw.d_int := true" for i in range(4)]
    body += ["v_i__1 := 0", f"kq := perm(lvloc(block_of({'v_s__0' if local else 'v_p__0'})).lv)", f"label lh_0"]
    body += [loop_frame(A, blk, hi), "while (v_i__1 < 4)"]
    invs = [f"invariant ({LO} <= v_i__1) && (v_i__1 <= {HI})", f"invariant acc(lvloc(block_of({'v_s__0' if local else 'v_p__0'})).lv, kq)"]
    invs += places(blk) + [f"invariant {A}", bound_line(A, blk, hi), flag_line(A, blk, hi), user_line(A, blk, hi, low)]
    body += ["  " + l for l in invs] + ["  decreases 4 - v_i__1", "{"]
    body += [f"  assert !((v_i__1 < 0) || (len({blk}) <= v_i__1)) //IDX", f"  tw := loc({blk}, v_i__1)", "  assert perm(tw.v_int) == write //PERM",
             f"  tw.v_int := {val}", "  tw.d_int := true", "  v_i__1 := v_i__1 + 1", "  " + loop_frame(A, blk, hi).strip(), "}"]
    pl = post_low if post_low is not None else low
    body += [f"assert forall q0: Int :: {{ loc({blk}, q0) }} ((0 <= q0) && (q0 < 4)) ==> (loc({blk}, q0).v_int >= {pl}) //AFTER"]
    params = "" if local else "p_p__0: Ref"
    alloc = []
    if local:
        alloc = ["method alloc_struct_S() returns (r: Ref)",
                 "  ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == 1)", "  ensures len(member(r, 0)) == 4",
                 "  ensures forall j: Int :: { loc(member(r, 0), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(r, 0), j).v_int)",
                 "  ensures forall j: Int :: { loc(member(r, 0), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(r, 0), j).d_int)",
                 "  ensures forall j: Int :: { loc(member(r, 0), j) } ((0 <= j) && (j < 4)) ==> (!loc(member(r, 0), j).d_int)",
                 "  ensures (lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)", "  decreases _", ""]
    fx(name, expect, comment, alloc, method("f_f__1", params, pre, post, body, "a fill of the member array"))


m_loop("m_loop_pa_fill", "verified", "F2 loop: fill p->a with 1, invariant nonneg(p->a) below i; after the loop every element", False, 1, post_low=0)
m_loop("m_loop_pa_fill_fail", "errors 1 @ USER", "F2 loop twin: the body writes -1", False, -1)
m_loop("m_loop_pa_past", "errors 2 @ BOUND FRAME", "F2 loop: the invariant says i + 1 elements: at i == 4 it claims 5 slots of int a[4]", False, 1,
       hi="((v_i__1 < 4) ? v_i__1 : 5)", prologue=True)
m_loop("m_loop_sa_fill", "verified", "F2 loop: the same over a local structure's s.a", True, 1, post_low=0)
m_loop("m_loop_sa_fill_fail", "errors 1 @ USER", "F2 loop twin over s.a", True, -1)


def m_check(name, expect, comment, val, hi=4, low=0, lvl="p"):
    blk = "member(v_p__0, 0)"
    rows_of = lambda c, n: f"(((-2147483648) <= (q0)) && ((q0) <= 2147483647)) && ((0 <= q0) && (q0 < {n}))"
    g = rows_of(0, hi)
    pre = shape_p() + atoms_m("requires")
    post = atoms_m("ensures")
    body = ["var v_p__0: Ref", "var tw: Ref", "var kq: Perm", "v_p__0 := p_p__0"]
    body += [f"tw := loc({blk}, {i})" + f"\n  tw.v_int := {val[i]}\n  tw.d_int := true" for i in range(4)]
    body += ["kq := perm(lvloc(block_of(v_p__0)).lv)",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} ({g}) ==> (!((q0 < 0) || (len({blk}) <= q0))) //BOUND",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} ({g}) ==> acc(loc({blk}, q0).v_int, wildcard) //PERM",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} ({g}) ==> acc(loc({blk}, q0).d_int, wildcard) //PERMD",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} ({g}) ==> loc({blk}, q0).d_int //FLAG",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} ({g}) ==> ((({LO} <= loc({blk}, q0).v_int) && (loc({blk}, q0).v_int <= {HI}))) //RANGE",
             f"assert {uq(f'loc({blk}, q0)', 'q0', nonneg('q0', hi, f'loc({blk}, q0).v_int', low))} //CHK"]
    fx(name, expect, comment, method("f_f__1", "p_p__0: Ref", pre, post, body, "check(cerastes_forall(nonneg, p->a, 4)) after writes"))


m_check("m_check_pa", "verified", "F2 check over p->a after writes", (1, 2, 3, 4))
m_check("m_check_pa_fail", "errors 1 @ CHK", "F2 check twin: p->a[1] == -1", (1, -1, 3, 4))
m_check("m_check_pa_past", "errors 1 @ BOUND", "F2 check: count 5 over int a[4] (the bound row; assumed afterwards, so nothing else fails)", (1, 2, 3, 4), hi=5)


# ---- applications over the member's array part ----
def app_inc(B, site):
    return f"(((block_of({B}) == block_of({site})) && (offset_of({site}) <= offset_of({B}))) && ((offset_of({B}) + 4) <= (offset_of({site}) + 4)))"


def conj(parts):
    out = parts[0]
    for x in parts[1:]:
        out = f"({out}) && ({x})"
    return out


def app_g(B, site):
    shape = f"({B} == null) || ((({B} == loc(block_of({B}), offset_of({B}))) && (0 <= offset_of({B}))) && (offset_of({B}) <= len(block_of({B}))))"
    return conj([f"({LO} <= 4) && (4 <= {HI})", shape, "0 < 4", f"{B} != null", shape, "0 <= 4",
                 f"(offset_of({B}) + 4) <= len(block_of({B}))", app_inc(B, site)])


B = f"loc({M}, 0)"
APPL = f"(({app_g(B, B)}) ? pf_first__0({B}, 4) : 0)"


def m_app(name, expect, comment, eq, amt=True, ens_eq=None):
    a = "amt_0" if amt else None
    pre = shape_p() + AMT + atoms_m("requires", a) + [f"requires {APPL} == {eq}"]
    post = atoms_m("ensures", a) + [f"ensures {APPL} == {ens_eq if ens_eq is not None else eq}"]
    body = [f"assert {APPL} == {ens_eq if ens_eq is not None else eq} //POST"]
    fx(name, expect, comment, method("f_f__1", "p_p__0: Ref, amt_0: Perm", pre, post, body, "first(p->a, 4) == eq in requires and ensures"))


m_app("m_app_contract", "verified", "F2 application over the member's array part in requires and ensures (reads(*p))", 1)
m_app("m_app_contract_fail", "errors 1 @ POST", "F2 application twin: ensures first(p->a, 4) == 2", 1, ens_eq=2)


def m_app_wf(name, expect, comment, obligation, keep_iii=False, owns=False, key="p_p__0"):
    m = "f_f__1"
    pf = f"hva_{m}__pf_first__0"
    h = H(m, "p_p__0_r0")
    pre = shape_p() + AMT + [f"requires ({LO} <= {pf}_pre({B}, 4)) && ({pf}_pre({B}, 4) <= {HI})",
                              f"requires ({LO} <= {pf}_post({B}, 4)) && ({pf}_post({B}, 4) <= {HI})"]
    if keep_iii:
        pre += [f"requires {app_inc(B, B)} ==> ({pf}_post({B}, 4) == {pf}_pre({B}, 4))"]
    rows = [f"assert true ==> {app_inc(B, B)} //FRAME", div_row(f"{pf}_pre({B}, 4) == 1", obligation)]
    fx(name, expect, comment, domain(m, [f"{pf}_{s}(x0: Ref, x1: Int): Int" for s in ("pre", "post")]),
       wf(m, "p_p__0: Ref, amt_0: Perm", pre, rows))


m_app_wf("m_app_wf", "verified", "F2 application ghost in f__wf; framing row over the array part (apply_frame)", f"hva_f_f__1__pf_first__0_pre({B}, 4)")
m_app_wf("m_app_wf_fail", "errors 1 @ DIV", "F2 application twin: 100 / (first - 1) with first == 1", f"hva_f_f__1__pf_first__0_pre({B}, 4) - 1")
m_app_wf("m_app_wf_post_free", "errors 1 @ DIV", "F2: no keep fact (iii) for a member argument: the post value is free", f"hva_f_f__1__pf_first__0_post({B}, 4)")


def m_app_check(name, expect, comment, val, eq):
    blk = M.replace("p_p__0", "v_p__0")
    B2 = f"loc({blk}, 0)"
    g = f"((0 <= q0) && (q0 < 4))"
    pre = shape_p() + atoms_m("requires")
    post = atoms_m("ensures")
    body = ["var v_p__0: Ref", "var tw: Ref", "v_p__0 := p_p__0"]
    body += [f"tw := loc({blk}, {i})\n  tw.v_int := {val[i]}\n  tw.d_int := true" for i in range(4)]
    body += [f"assert (({LO} <= 4) && (4 <= {HI}))", f"assert 0 <= 4 //PURE1", f"assert (offset_of({B2}) + 4) <= len(block_of({B2})) //PURE2",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} {g} ==> (!((q0 < 0) || (len({blk}) <= q0))) //BOUND",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} {g} ==> acc(loc({blk}, q0).v_int, wildcard) //PERM",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} {g} ==> loc({blk}, q0).d_int //FLAG",
             f"assert forall q0: Int :: {{ loc({blk}, q0) }} {g} ==> ((({LO} <= loc({blk}, q0).v_int) && (loc({blk}, q0).v_int <= {HI}))) //RANGE",
             "assert 0 < 4 //VAL", f"assert pf_first__0({B2}, 4) == {eq} //CHK"]
    fx(name, expect, comment, method("f_f__1", "p_p__0: Ref", pre, post, body, "check(first(p->a, 4) == eq) after writes"))


m_app_check("m_app_check", "verified", "F2 application in a check: callee lines and rows over the member block", (1, 2, 3, 4), 1)
m_app_check("m_app_check_fail", "errors 1 @ CHK", "F2 application check twin: first == 2", (1, 2, 3, 4), 2)


# ---- item 10: a callee with a quantified requires clause at such an argument ----
APPQ_G = lambda: f"(({app_g(B, B)}) && {q_m()})"
APPQ = f"(({app_g(B, B)} && {q_m()}) ? pf_firstq__0({B}, 4) : 0)"


def m_appq(name, expect, comment, eq_low, req_clause=True, ens_low=None):
    a = "amt_0"
    pre = shape_p() + AMT + atoms_m("requires", a) + ([f"requires {q_m()}"] if req_clause else []) + [f"requires {APPQ} >= {eq_low}"]
    el = eq_low if ens_low is None else ens_low
    post = atoms_m("ensures", a) + [f"ensures {APPQ} >= {el}"]
    body = [f"assert {APPQ} >= {el} //POST"]
    fx(name, expect, comment, [FIRSTQ], method("f_f__1", "p_p__0: Ref, amt_0: Perm", pre, post, body, "firstq(p->a, 4) >= low"))


def c_appq(name, expect, comment, val):
    blk = M.replace("p_p__0", "v_p__0")
    B2 = f"loc({blk}, 0)"
    g = f"((0 <= q0) && (q0 < 4))"
    pre = shape_p() + atoms_m("requires")
    body = ["var v_p__0: Ref", "var tw: Ref", "v_p__0 := p_p__0"]
    body += [f"tw := loc({blk}, {i})\n  tw.v_int := {val[i]}\n  tw.d_int := true" for i in range(4)]
    body += [f"assert forall q0: Int :: {{ loc({blk}, q0) }} {g} ==> acc(loc({blk}, q0).v_int, wildcard) //PERM",
             f"assert {uq(f'loc({blk}, q0)', 'q0', nonneg('q0', 4, f'loc({blk}, q0).v_int', 0))} //PRE",
             f"assert pf_firstq__0({B2}, 4) >= 0 //CHK"]
    fx(name, expect, comment, [FIRSTQ], method("f_f__1", "p_p__0: Ref", pre, atoms_m("ensures"), body, "check(firstq(p->a, 4) >= 0): the quantified pure line first"))


m_appq("m_appq_contract", "verified", "item 10: a pure callee's quantified requires clause at p->a in a contract", 0)
m_appq("m_appq_contract_fail", "errors 1 @ POST", "item 10 twin: ensures firstq >= 1 (only >= 0 is known)", 0, ens_low=1)
m_appq("m_appq_noclause", "verified", "item 10 control: no user quantifier: the application's requires reduces to its guard (no error: it is `default >= 0`)", 0, req_clause=False)
m_appq("m_appq_noclause_strong_fail", "errors 1 @ POST", "item 10 control: without the clause the app is not evaluated to firstq: ensures >= 1", 0, req_clause=False, ens_low=1)
c_appq("m_appq_check", "verified", "item 10 in a check: precondition row, then the application", (1, 2, 3, 4))
c_appq("m_appq_check_fail", "errors 1 @ PRE", "item 10 check twin: p->a[1] == -1", (1, -1, 3, 4))


def m_appq_wf(name, expect, comment, obligation, clause=True):
    m = "f_f__1"
    pf = f"hva_{m}__pf_firstq__0"
    h = H(m, "p_p__0_r0")
    q = gq(h, "pre")
    G2 = f"(({app_g(B, B)}) && {q})"
    pre = shape_p() + AMT + [rng_fact(h, "pre"), f"requires ({LO} <= {pf}_pre({B}, 4)) && ({pf}_pre({B}, 4) <= {HI})",
                              f"requires {G2} ==> (({pf}_pre({B}, 4) >= 0))"]
    rows = [f"assert true ==> {app_inc(B, B)} //FRAME", fq_frame("true", h, "pre", fr_m("q0")),
            f"assert true ==> {q} //PRE" if clause else "assert true", div_row(f"{pf}_pre({B}, 4) >= 0", obligation)]
    if clause:
        pre = pre + [f"requires {q}"]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0", states=("pre",)) + [f"{pf}_pre(x0: Ref, x1: Int): Int"]),
       wf(m, "p_p__0: Ref, amt_0: Perm", pre, rows))


m_appq_wf("m_appq_wf", "verified", "item 10 in f__wf: V holds the clause over hvq; fact (ii) gives firstq >= 0", f"hva_f_f__1__pf_firstq__0_pre({B}, 4) + 1")
m_appq_wf("m_appq_wf_fail", "errors 1 @ DIV", "item 10 twin: 100 / firstq", f"hva_f_f__1__pf_firstq__0_pre({B}, 4)")


# ======================= the planted wrong ones =======================
# each *_right states a wrong contract: it must fail; its *_planted carries the fault: verified (the evidence that the rule is needed)
def two_ghost(name, expect, comment, shared, req_h, ob_h, extra_pre=(), ob_slot="0", req_st="pre", ob_st="pre", sig_params="p_p__0: Ref, p_q__0: Ref"):
    m = "f_f__1"
    a = H(m, req_h)
    b = H(m, ob_h if not shared else req_h)
    wpre = [rng_fact(a, "pre"), rng_fact(a, "post"), hv_range("hv_e0_pre"), f"requires {b}_pre({ob_slot}) == hv_e0_pre"]
    if not shared:
        wpre += [rng_fact(b, "pre")]
    wpre += list(extra_pre)
    rows = [div_row(gq(a, "pre") + " && true", "hv_e0_pre + 1")]
    keys = [req_h] + ([] if shared else [ob_h])
    fx(name, expect, comment, domain(m, ghosts(m, *keys)), wf(m, sig_params + ", hv_e0_pre: Int", wpre, rows))


two_ghost("x_formal_right", "errors 1 @ DIV", "WRONG contract: nonneg(p->a) says nothing of q[0]; own ghosts: must fail", False,
          "p_p__0_r0", "p_q__0")
two_ghost("x_formal_planted", "verified", "PLANTED: one ghost for p->a and the formal q: the wrong contract verifies", True,
          "p_p__0_r0", "p_q__0")
two_ghost("x_twostruct_right", "errors 1 @ DIV", "WRONG contract: nonneg(p->a) says nothing of q->a[0]: must fail", False,
          "p_p__0_r0", "p_q__0_r0")
two_ghost("x_twostruct_planted", "verified", "PLANTED: one ghost for p->a and q->a: verifies", True, "p_p__0_r0", "p_q__0_r0")


def p1a(name, expect, comment, tied):
    """p[1].a[0]: has no key and no tie (item 5); tied as p->a[0] it proves what holds only if p[1].a were p->a"""
    m = "f_f__1"
    h = H(m, "p_p__0_r0")
    wpre = [rng_fact(h, "pre"), hv_range("hv_e0_pre")]
    if tied:
        wpre += [f"requires {h}_pre(0) == hv_e0_pre"]
    rows = [div_row(gq(h, "pre") + " && true", "hv_e0_pre + 1")]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0", states=("pre",))), wf(m, "p_p__0: Ref, hv_e0_pre: Int", wpre, rows))


p1a("x_p1a_right", "errors 1 @ DIV", "WRONG contract: nonneg(p->a) and 100/(p[1].a[0]+1): p[1].a[0] is a plain scalar ghost, untied", False)
p1a("x_p1a_planted", "verified", "PLANTED: p[1].a[0] tied to hvq_p_r0(0) as if it were p->a[0]: verifies", True)


def x_global(name, expect, comment, shared):
    m = "f_f__1"
    hp, hg = H(m, "p_p__0"), H(m, "GB_g__0")
    used = hp if shared else hg
    wpre = shape_g() + [rng_fact(hp, "pre"), hv_range("hv_e0_pre"), f"requires {used}_pre({'offset_of(p_p__0) + 0' if shared else '0'}) == hv_e0_pre"]
    if not shared:
        wpre += [rng_fact(hg, "pre")]
    rows = [div_row(gq(hp, "pre", idx="(q0 - offset_of(p_p__0))") + " && true", "hv_e0_pre + 1")]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0", states=("pre",)) + ([] if shared else ghosts(m, "GB_g__0", states=("pre",)))),
       wf(m, "p_p__0: Ref, hv_e0_pre: Int", wpre + ["requires offset_of(p_p__0) == 0"], rows))


x_global("x_global_right", "errors 1 @ DIV", "WRONG contract: nonneg(p) says nothing of g[0]: must fail", False)
x_global("x_global_planted", "verified", "PLANTED: g[0] under the formal p's ghost: verifies", True)


def x_range_d(name, expect, comment, planted, interval=4):
    """(d) for a member root from a RANGE atom: reads_range(p, n) with n possibly 0 beside owns(*p)"""
    m = "f_f__1"
    h = H(m, "p_p__0_r0")
    params = "p_p__0: Ref, p_n__1: Int, amt_0: Perm, hv_e0_pre: Int, hv_e0_post: Int"
    wpre = shape_p() + AMT + ["requires 0 <= p_n__1", hv_range("hv_e0_pre"), hv_range("hv_e0_post"), rng_fact(h, "pre"), rng_fact(h, "post"),
                              f"requires {h}_pre(2) == hv_e0_pre", f"requires {h}_post(2) == hv_e0_post"]
    if planted:
        wpre += [keep(h, "0 <= p_n__1", interval)]
    rows = [div_row("true", "hv_e0_post - hv_e0_pre + 1")]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0")), wf(m, params, wpre, rows))


x_range_d("x_range_d_right", "errors 1 @ DIV", "WRONG contract: owns(*p) reads_range(p, 0): 100/(post p->a[2] - pre + 1): must fail", False)
x_range_d("x_range_d_planted", "verified", "PLANTED: (d) for the member root from the range atom (guard 0 <= n): verifies", True)


def x_wide(name, expect, comment, interval):
    """(d) over more than N slots (N = 4): slot 5 has no framed read; does Silicon see a difference?"""
    m = "f_f__1"
    h = H(m, "p_p__0_r0")
    params = "p_p__0: Ref, amt_0: Perm, hv_e0_pre: Int, hv_e0_post: Int"
    wpre = shape_p() + AMT + [hv_range("hv_e0_pre"), hv_range("hv_e0_post"), rng_fact(h, "pre"), rng_fact(h, "post"),
                              f"requires {h}_pre(5) == hv_e0_pre", f"requires {h}_post(5) == hv_e0_post", keep(h, "true", interval)]
    rows = [f"assert true ==> {fr_m(5)} //FRAME", div_row("true", "hv_e0_post - hv_e0_pre + 1")]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0")), wf(m, params, wpre, rows))


x_wide("x_wide_right", "errors 1 @ FRAME", "(d) over 0<=s<4: p->a[5] unframed; the failed frame row is assumed afterwards (contradiction), so the DIV is not reported", 4)
x_wide("x_wide_planted", "errors 1 @ FRAME", "PLANTED (d) over 0<=s<8: the framing row still fails; the DIV now verifies: the fault is visible only beside it", 8)


def x_c_member_formal(name, expect, comment, planted):
    m = "f_f__1"
    a, b = H(m, "p_p__0_r0"), H(m, "p_q__0")
    wpre = ["requires block_of(p_p__0) == block_of(p_q__0)", rng_fact(a, "pre"), rng_fact(b, "pre"), hv_range("hv_e0_pre"),
            f"requires {b}_pre(0) == hv_e0_pre"]
    if planted:
        wpre += [f"requires block_of(p_p__0) == block_of(p_q__0) ==> (forall s: Int :: {{ {a}_pre(s) }} {{ {b}_pre(s) }} {a}_pre(s) == {b}_pre(s))"]
    rows = [div_row(gq(a, "pre") + " && true", "hv_e0_pre + 1")]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0", "p_q__0", states=("pre",))), wf(m, "p_p__0: Ref, p_q__0: Ref, hv_e0_pre: Int", wpre, rows))


x_c_member_formal("x_c_mf_right", "errors 1 @ DIV", "WRONG: nonneg(p->a), q[0] on p's block (premise modelled): p->a is another block: must fail", False)
x_c_member_formal("x_c_mf_planted", "verified", "PLANTED: fact (c) between a member root and a formal under block_of(p) == block_of(q): verifies", True)


def x_c_member_member(name, expect, comment, planted):
    m = "f_f__1"
    a, b = H(m, "p_p__0_r0"), H(m, "p_q__0_r0")
    wpre = ["requires block_of(p_p__0) == block_of(p_q__0)", "requires offset_of(p_q__0) == offset_of(p_p__0) + 1", rng_fact(a, "pre"),
            rng_fact(b, "pre"), hv_range("hv_e0_pre"), f"requires {b}_pre(0) == hv_e0_pre"]
    if planted:
        wpre += [f"requires block_of(p_p__0) == block_of(p_q__0) ==> (forall s: Int :: {{ {a}_pre(s) }} {{ {b}_pre(s) }} {a}_pre(s) == {b}_pre(s))"]
    rows = [div_row(gq(a, "pre") + " && true", "hv_e0_pre + 1")]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0", "p_q__0_r0", states=("pre",))), wf(m, "p_p__0: Ref, p_q__0: Ref, hv_e0_pre: Int", wpre, rows))


x_c_member_member("x_c_mm_right", "errors 1 @ DIV", "WRONG: p == &v[0], q == &v[1]: nonneg(p->a) says nothing of q->a: must fail", False)
x_c_member_member("x_c_mm_planted", "verified", "PLANTED: fact (c) between two member roots on one block: verifies", True)


def x_noatom(name, expect, comment, planted):
    """a global read without its atom: the framing row is the block test only (the planted) or has no site at all (right)"""
    m = "f_f__1"
    h = H(m, "GB_g__0")
    site = fr_g("q0") if planted else "false"
    pre = shape_g() + [rng_fact(h, "pre")]
    rows = [fq_frame("true", h, "pre", site)]
    fx(name, expect, comment, domain(m, ghosts(m, "GB_g__0", states=("pre",))), wf(m, "", pre, rows))


x_noatom("x_noatom_right", "errors 1 @ FRAME", "requires forall(nonneg, g, 4) with no owns/reads of g: the framing row is `false`", False)
x_noatom("x_noatom_planted", "verified", "PLANTED: the framing row is the block test with no atom: verifies (the wrong contract passes f__wf)", True)


def x_noatom_method(name, expect, comment, planted):
    pre = shape_g() + [f"requires {q_g()}"] if planted else shape_g() + [f"requires {uq(f'loc({G}, q0)', 'q0', nonneg('q0', 4, 'false ? loc(GB_g__0(), q0).v_int : 0', 0))}"]
    fx(name, expect, comment, method("f_f__1", "", pre, [], ["assert true"], "a method with the clause and no atom"))


x_noatom_method("x_noatom_method_planted", "errors 1", "PLANTED (method mode): the block test with no atom: Viper's own `insufficient permission` in the requires (fail closed: the method cannot be framed)", True)


def x_app_keep(name, expect, comment, planted):
    """(iii) for a member application written under owns(*p): post == pre although the body may write"""
    m = "f_f__1"
    pf = f"hva_{m}__pf_first__0"
    pre = shape_p() + AMT + [f"requires ({LO} <= {pf}_pre({B}, 4)) && ({pf}_pre({B}, 4) <= {HI})",
                              f"requires ({LO} <= {pf}_post({B}, 4)) && ({pf}_post({B}, 4) <= {HI})"]
    if planted:
        pre += [f"requires {app_inc(B, B)} ==> ({pf}_post({B}, 4) == {pf}_pre({B}, 4))"]
    rows = [div_row("true", f"{pf}_post({B}, 4) - {pf}_pre({B}, 4) + 1")]
    fx(name, expect, comment, domain(m, [f"{pf}_{s}(x0: Ref, x1: Int): Int" for s in ("pre", "post")]), wf(m, "p_p__0: Ref, amt_0: Perm", pre, rows))


x_app_keep("x_appkeep_right", "errors 1 @ DIV", "WRONG: owns(*p), 100/(first_post - first_pre + 1): must fail", False)
x_app_keep("x_appkeep_planted", "verified", "PLANTED: (iii) for the member argument under owns: verifies", True)


def x_cell_d(name, expect, comment, planted):
    """(d) from reads(p->n) for p->a: the cell atom does not hold the member (only where its member path is a prefix)"""
    m = "f_f__1"
    h = H(m, "p_p__0_r0")
    params = "p_p__0: Ref, amt_0: Perm, hv_e0_pre: Int, hv_e0_post: Int"
    wpre = shape_p() + AMT + [hv_range("hv_e0_pre"), hv_range("hv_e0_post"), rng_fact(h, "pre"), rng_fact(h, "post"),
                              f"requires {h}_pre(2) == hv_e0_pre", f"requires {h}_post(2) == hv_e0_post"]
    if planted:
        wpre += [keep(h)]
    rows = [div_row("true", "hv_e0_post - hv_e0_pre + 1")]
    fx(name, expect, comment, domain(m, ghosts(m, "p_p__0_r0")), wf(m, params, wpre, rows))


x_cell_d("x_celld_right", "errors 1 @ DIV", "WRONG: owns(p->a) reads(p->n): p->a may change: must fail", False)
x_cell_d("x_celld_planted", "verified", "PLANTED: (d) for p->a from reads(p->n): verifies", True)



# ---- gs.a: a global structure's member array (root a global, root path r0) ----
GS = "GB_gs__2()"
GSM = f"member(loc({GS}, 0), 0)"    # gs.a


def gs_shape():
    return [f"requires (((len({GS}) == 1) && (lvloc({GS}) == loc({GS}, (-2)))) && (len(member(loc({GS}, 0), 0)) == 4))"]


def gs_atoms(kw, amt=None):
    a = f", {amt}" if amt else ""
    f = "forall k: Int :: { loc(" + GSM + ", k) } ((0 <= k) && (k < 4)) ==> "
    return [f"{kw} {f}acc(loc({GSM}, k).v_int{a})", f"{kw} {f}acc(loc({GSM}, k).d_int{a})", f"{kw} {f}loc({GSM}, k).d_int",
            f"{kw} {f}((({LO} <= loc({GSM}, k).v_int) && (loc({GSM}, k).v_int <= {HI})))", f"{kw} acc(lvloc({GS}).lv{a})"]


def gs_contract(name, expect, comment, low=0, amt=False, write=None):
    a = "amt_0" if amt else None
    params = "amt_0: Perm" if amt else ""
    pre = gs_shape() + (AMT if amt else []) + gs_atoms("requires", a) + [f"requires {q_m(blk=GSM)}"]
    post = gs_atoms("ensures", a) + [f"ensures {q_m(low, blk=GSM)}"]
    body = []
    if write is not None:
        body += ["var tw: Ref", f"tw := loc({GSM}, 1)", "assert perm(tw.v_int) == write //PERM", f"tw.v_int := {write}"]
    body += [f"assert {q_m(low, blk=GSM)} //POST"]
    m = "f_f__1"
    h = H(m, "GB_gs__2_r0")
    wpre = gs_shape() + (AMT if amt else []) + [rng_fact(h, "pre"), rng_fact(h, "post")] + ([keep(h)] if amt else [])
    rows = [fq_frame("true", h, "pre", fr_m("q0", GSM)), fq_frame(gq(h, "pre"), h, "post", fr_m("q0", GSM))]
    fx(name, expect, comment, domain(m, ghosts(m, "GB_gs__2_r0")), method(m, params, pre, post, body, "cerastes_forall(nonneg, gs.a, 4)"),
       wf(m, params, wpre, rows))


gs_contract("gs_own_both", "verified", "F2 gs.a under owns(gs), method and f__wf, ghost rooted at the global with root path r0")
gs_contract("gs_own_both_ens_fail", "errors 1 @ POST", "F2 gs.a twin: ensures `>= 1`", low=1)
gs_contract("gs_reads_both", "verified", "F2 gs.a under reads(gs): (d) over 0 <= s < 4", amt=True)
gs_contract("gs_write_fail", "errors 1 @ POST", "F2 gs.a twin: the body writes gs.a[1] := -1", write=-1)


def x_appq_row(name, expect, comment, planted):
    """item 10: the f__wf row of the callee's quantified clause at p->a, in a contract whose requires does not give it"""
    m = "f_f__1"
    h = H(m, "p_p__0_r0")
    q = gq(h, "pre")
    mpre = shape_p() + AMT + atoms_m("requires", "amt_0")
    post = atoms_m("ensures", "amt_0") + [f"ensures {APPQ} >= 0"]
    wpre = shape_p() + AMT + [rng_fact(h, "pre")]
    rows = [f"assert true ==> {app_inc(B, B)} //FRAME", fq_frame("true", h, "pre", fr_m("q0"))]
    if not planted:
        rows += [f"assert true ==> {q} //PRE"]
    fx(name, expect, comment, [FIRSTQ], domain(m, ghosts(m, "p_p__0_r0", states=("pre",))),
       method(m, "p_p__0: Ref, amt_0: Perm", mpre, post, [f"assert {APPQ} >= 0 //POST"], "ensures firstq(p->a, 4) >= 0"),
       wf(m, "p_p__0: Ref, amt_0: Perm", wpre, rows))


x_appq_row("x_appqrow_right", "errors 1 @ PRE", "WRONG contract: firstq(p->a, 4) with nothing about p->a: the clause's row in f__wf fails", False)
x_appq_row("x_appqrow_planted", "verified", "PLANTED: the row left out: the method takes the guard's default, the wrong contract verifies", True)


# ---- F3: an application over a global array in a contract ----
BG = f"loc({G}, 0)"


def g_app(name, expect, comment, eq, ens_eq=None):
    g = app_g(BG, BG)
    appl = f"(({g}) ? pf_first__0({BG}, 4) : 0)"
    el = eq if ens_eq is None else ens_eq
    pre = shape_g() + AMT + atoms_g("requires", "amt_0") + [f"requires {appl} == {eq}"]
    post = atoms_g("ensures", "amt_0") + [f"ensures {appl} == {el}"]
    m = "f_f__1"
    pf = f"hva_{m}__pf_first__0"
    wpre = shape_g() + AMT + [f"requires ({LO} <= {pf}_{st}({BG}, 4)) && ({pf}_{st}({BG}, 4) <= {HI})" for st in ("pre", "post")]
    rows = [f"assert true ==> {app_inc(BG, BG)} //FRAME", div_row(f"{pf}_pre({BG}, 4) == {eq}", f"{pf}_pre({BG}, 4)")]
    fx(name, expect, comment, domain(m, [f"{pf}_{s}(x0: Ref, x1: Int): Int" for s in ("pre", "post")]),
       method(m, "amt_0: Perm", pre, post, [f"assert {appl} == {el} //POST"], "first(g, 4)"), wf(m, "amt_0: Perm", wpre, rows))


g_app("g_app", "verified", "F3 application over g under reads(g), method and f__wf; no keep fact", 1)
g_app("g_app_fail", "errors 1 @ POST", "F3 application twin: ensures first(g, 4) == 2", 1, ens_eq=2)


# ---- an application over the member's array part in a loop invariant (apply_inv) ----
def m_app_loop(name, expect, comment, eq):
    blk = "member(v_p__0, 0)"
    B2 = f"loc({blk}, 0)"
    place_inc = f"(((block_of({B2}) == block_of(loc({blk}, 0))) && (0 <= offset_of({B2}))) && ((offset_of({B2}) + 4) <= 4))"
    A = "(0 <= v_i__1) && (v_i__1 <= 3)"
    pre = shape_p() + atoms_m("requires")
    post = atoms_m("ensures")
    g = app_g(B2, B2).replace(app_inc(B2, B2), place_inc)
    appl = f"(({g}) ? pf_first__0({B2}, 4) : 0)"
    body = ["var v_p__0: Ref", "var v_i__1: Int", "var tw: Ref", "var kq: Perm", "v_p__0 := p_p__0", f"tw := loc({blk}, 0)", "tw.v_int := 1",
            "v_i__1 := 0", "kq := perm(lvloc(block_of(v_p__0)).lv)", "label lh_0", f"assert ({A}) ==> {place_inc} //FRAME",
            "while (v_i__1 < 3)"]
    q = "forall q0: Int :: { loc(" + blk + ", q0) } (((-2147483648) <= q0) && (q0 <= 2147483647)) && ((0 <= q0) && (q0 < 4)) ==> "
    invs = [f"invariant ({LO} <= v_i__1) && (v_i__1 <= {HI})", "invariant acc(lvloc(block_of(v_p__0)).lv, kq)"] + places(blk)
    invs += [f"invariant {A}", f"invariant ({A}) ==> ({q}(!((q0 < 0) || (len({blk}) <= q0)))) //BOUND",
             f"invariant ({A}) ==> ({q}loc({blk}, q0).d_int) //FLAG", f"invariant ({A}) ==> ({B2} != null) //NONNULL",
             f"invariant ({A}) ==> (0 <= 4) //PURE", f"invariant ({A}) ==> (0 < 4) //VAL", f"invariant {appl} == {eq} //USER"]
    body += ["  " + l for l in invs] + ["  decreases 3 - v_i__1", "{", "  v_i__1 := v_i__1 + 1", f"  assert ({A}) ==> {place_inc} //FRAME", "}"]
    fx(name, expect, comment, method("f_f__1", "p_p__0: Ref", pre, post, body, "a loop invariant applying first(p->a, 4)"))


m_app_loop("m_app_loop", "verified", "F2 application in a loop invariant: apply_inv over the member's place", 1)
m_app_loop("m_app_loop_fail", "errors 1 @ USER", "F2 application loop twin: first == 2 (entry; the body end is assumed)", 2)


# ======================= addendum (report 2) =======================
SNDV = open(os.path.join(HERE, "proxy/snd.vpr")).read()
SND = SNDV[SNDV.index("function pf_snd__0("):SNDV.index("// C/C++ function `f`")]
SUMV = open(os.path.join(HERE, "proxy/sum.vpr")).read()
SUMF = SUMV[SUMV.index("function pf_sum_to__0("):SUMV.index("// cerastes:trusted-contract")]


def inc_n(B, site, n, size=4):
    return f"(((block_of({B}) == block_of({site})) && (offset_of({site}) <= offset_of({B}))) && ((offset_of({B}) + {n}) <= (offset_of({site}) + {size})))"


def shp(B):
    return f"({B} == null) || ((({B} == loc(block_of({B}), offset_of({B}))) && (0 <= offset_of({B}))) && (offset_of({B}) <= len(block_of({B}))))"


def G_of(B, n, inc):
    return conj([f"({LO} <= {n}) && ({n} <= {HI})", shp(B), f"0 < {n}", f"{B} != null", shp(B), f"0 <= {n}",
                 f"(offset_of({B}) + {n}) <= len(block_of({B}))", inc])


def app_of(fn, B, n, inc=None):
    g = G_of(B, n, inc if inc else inc_n(B, B, n))
    return f"(({g}) ? {fn}({B}, {n}) : 0)"


F1 = lambda n=4: app_of("pf_first__0", BG, n)
S3 = lambda: app_of("pf_snd__0", BG, 3, inc_n(BG, BG, 3))


def wf_hva_range(m, fn, n, states=("pre", "post")):
    pf = f"hva_{m}__{fn}"
    return [f"requires ({LO} <= {pf}_{st}({BG}, {n})) && ({pf}_{st}({BG}, {n}) <= {HI})" for st in states]


def g_apps(name, expect, comment, post_low=0, amt=False, write=None, atom=True, req_eq=0):
    """requires first(g,4) == 0, snd(g,3) == 0 (reads) ; ensures snd(g,3) == post"""
    a = "amt_0" if amt else None
    params = "amt_0: Perm" if amt else ""
    atoms = (lambda kw: atoms_g(kw, a)) if atom else (lambda kw: [])
    reqs = [f"requires {F1()} == {req_eq}"] + ([f"requires {S3()} == 0"] if amt else [])
    pre = shape_g() + (AMT if amt else []) + atoms("requires") + reqs
    post = atoms("ensures") + [f"ensures {S3()} == {post_low}"]
    body = []
    if write is not None:
        body += ["var tw: Ref", f"tw := loc({G}, 1)", "assert perm(tw.v_int) == write //PERM", f"tw.v_int := {write}", "tw.d_int := true"]
    body += [f"assert {S3()} == {post_low} //POST"]
    m = "f_f__1"
    pf1, pfs = f"hva_{m}__pf_first__0", f"hva_{m}__pf_snd__0"
    fr = lambda n: f"assert true ==> {inc_n(BG, BG, n) if atom else 'false'} //FRAME"
    wpre = shape_g() + (AMT if amt else []) + wf_hva_range(m, "pf_first__0", 4) + wf_hva_range(m, "pf_snd__0", 3)
    rows = [fr(4), fr(3)]
    fx(name, expect, comment, [SND], domain(m, [f"{pf1}_{st}(x0: Ref, x1: Int): Int" for st in ("pre", "post")] +
                                            [f"{pfs}_{st}(x0: Ref, x1: Int): Int" for st in ("pre", "post")]),
       method(m, params, pre, post, body, "first(g, 4) == 0 and snd(g, 3)"), wf(m, params, wpre, rows))


g_apps("g_apps_own", "verified", "F3 applications over g under owns(g): the body writes g[1] := 0, ensures snd(g,3) == 0", write=0)
g_apps("g_apps_own_fail", "errors 1 @ POST", "F3 twin: the body writes g[1] := 1", write=1)
g_apps("g_apps_reads", "verified", "F3 applications over g under reads(g)", amt=True)
g_apps("g_apps_reads_fail", "errors 1 @ POST", "F3 reads twin: ensures snd(g,3) == 1", amt=True, post_low=1)
def g_apps_noatom_one(name, expect, comment):
    m = "f_f__1"
    pf1 = f"hva_{m}__pf_first__0"
    pre = shape_g() + [f"requires {app_of('pf_first__0', BG, 4, 'false')} == 0"]
    wpre = shape_g() + wf_hva_range(m, "pf_first__0", 4)
    fx(name, expect, comment, domain(m, [f"{pf1}_{st}(x0: Ref, x1: Int): Int" for st in ("pre", "post")]),
       method(m, "", pre, [], ["assert true"], "first(g, 4) == 0, no atom"), wf(m, "", wpre, ["assert true ==> false //FRAME"]))


g_apps_noatom_one("g_apps_noatom_one", "errors 1 @ FRAME", "F3: no atom on g: permission (one row)")


def g_apps_caller(name, expect, comment, vals):
    callee = method("f_callee__2", "", shape_g() + atoms_g("requires") + [f"requires {F1()} == 0", f"requires {S3()} == 0"],
                    atoms_g("ensures") + [f"ensures {S3()} == 0"], [f"assert {S3()} == 0 //CPOST"], "the callee")
    m = "caller__9"
    body = ["var tw: Ref", "var kq: Perm"]
    for i, v in enumerate(vals):
        body += [f"tw := loc({G}, {i})", f"tw.v_int := {v}", "tw.d_int := true"]
    body += [f"assert {F1()} == 0 //PRE", f"assert {S3()} == 0 //PRE", "f_callee__2()", f"assert {S3()} == 0 //POST"]
    fx(name, expect, comment, [SND], callee, method(m, "", shape_g() + atoms_g("requires"), [], body, "a caller of the applications"))


g_apps_caller("g_apps_caller", "verified", "F3: a caller establishes both applications' requires and keeps the ensures", (0, 0, 3, 4))
g_apps_caller("g_apps_caller_fail", "errors 1 @ PRE", "F3 caller twin: g[0] == 5 (first(g,4) == 0 fails)", (5, 0, 3, 4))


# ---- item 10 at a global ----
def g_appq(name, expect, comment, eq_low=0, ens_low=None, clause=True, wfrow=True, planted_only=False):
    q = q_g()
    appq = f"(({G_of(BG, 4, inc_n(BG, BG, 4))} && {q}) ? pf_firstq__0({BG}, 4) : 0)"
    el = eq_low if ens_low is None else ens_low
    pre = shape_g() + AMT + atoms_g("requires", "amt_0") + ([f"requires {q}"] if clause else []) + ([f"requires {appq} >= {eq_low}"] if clause else [])
    post = atoms_g("ensures", "amt_0") + [f"ensures {appq} >= {el}"]
    m = "f_f__1"
    pf = f"hva_{m}__pf_firstq__0"
    h = H(m, "GB_g__0")
    gqq = gq(h, "pre")
    wpre = shape_g() + AMT + [rng_fact(h, "pre"), f"requires ({LO} <= {pf}_pre({BG}, 4)) && ({pf}_pre({BG}, 4) <= {HI})"]
    wpre += [f"requires (({G_of(BG, 4, inc_n(BG, BG, 4))}) && {gqq}) ==> ({pf}_pre({BG}, 4) >= 0)"] + ([f"requires {gqq}"] if clause else [])
    rows = [f"assert true ==> {inc_n(BG, BG, 4)} //FRAME", fq_frame("true", h, "pre", fr_g("q0"))]
    if wfrow:
        rows += [f"assert true ==> {gqq} //PRE", div_row(f"{pf}_pre({BG}, 4) >= 0", f"{pf}_pre({BG}, 4) + 1")]
    fx(name, expect, comment, [FIRSTQ], domain(m, ghosts(m, "GB_g__0", states=("pre",)) + [f"{pf}_pre(x0: Ref, x1: Int): Int"]),
       method(m, "amt_0: Perm", pre, post, [f"assert {appq} >= {el} //POST"], "firstq(g, 4) >= low"), wf(m, "amt_0: Perm", wpre, rows))


g_appq("g_appq", "verified", "item 10 at g: contract, f__wf, under reads(g)")
g_appq("g_appq_fail", "errors 1 @ POST", "item 10 at g twin: ensures firstq(g,4) >= 1", ens_low=1)
g_appq("g_appq_row_right", "errors 1 @ PRE", "WRONG contract: firstq(g,4) with nothing about g: the clause's row fails", clause=False)
g_appq("g_appq_row_planted", "verified", "PLANTED: the row left out: the wrong contract verifies", clause=False, wfrow=False)


# ---- apply_inv over a member array (record 0062 item 7) ----
def alloc_sa():
    return ["method alloc_struct_S() returns (r: Ref)", "  ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == 1)",
            "  ensures len(member(r, 0)) == 4",
            "  ensures forall j: Int :: { loc(member(r, 0), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(r, 0), j).v_int)",
            "  ensures forall j: Int :: { loc(member(r, 0), j) } ((0 <= j) && (j < 4)) ==> acc(loc(member(r, 0), j).d_int)",
            "  ensures forall j: Int :: { loc(member(r, 0), j) } ((0 <= j) && (j < 4)) ==> (!loc(member(r, 0), j).d_int)",
            "  ensures (lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)", "  decreases _", ""]


def m_sum_loop(name, expect, comment, local, count="v_i__2", write=None):
    blk = "member(v_s__0, 0)" if local else "member(v_p__0, 0)"
    B2 = f"loc({blk}, 0)"
    A = "(0 <= v_i__2) && (v_i__2 <= 4)"
    frame = lambda: f"(((block_of({B2}) == block_of(loc({blk}, 0))) && (0 <= offset_of({B2}))) && ((offset_of({B2}) + {count}) <= 4))"
    g = conj([f"({LO} <= {count}) && ({count} <= {HI})", shp(B2), f"0 <= {count}", f"{B2} != null", shp(B2), f"0 <= {count}",
              f"(offset_of({B2}) + {count}) <= len(block_of({B2}))", frame()])
    appl = f"(({g}) ? pf_sum_to__0({B2}, {count}) : 0)"
    q = f"forall q0: Int :: {{ loc({blk}, q0) }} ((({LO} <= q0) && (q0 <= {HI})) && ((0 <= q0) && (q0 < {count}))) ==> "
    pre = [] if local else shape_p() + atoms_m("requires")
    post = [] if local else atoms_m("ensures")
    root = "v_s__0" if local else "v_p__0"
    body = [f"var {root}: Ref", "var v_s__1: Int", "var v_i__2: Int", "var tw: Ref", "var kq: Perm"]
    body += ["v_s__0 := alloc_struct_S()" if local else "v_p__0 := p_p__0"]
    if local:
        body += [f"tw := loc({blk}, {i})\n  tw.v_int := {i + 1}\n  tw.d_int := true" for i in range(4)]
    body += ["v_s__1 := 0", "v_i__2 := 0", f"kq := perm(lvloc(block_of({root})).lv)", "label lh_0", f"assert ({A}) ==> {frame()} //FRAME",
             "while (v_i__2 < 4)"]
    invs = ["invariant ((-9223372036854775808) <= v_s__1) && (v_s__1 <= 9223372036854775807)",
            f"invariant ({LO} <= v_i__2) && (v_i__2 <= {HI})", f"invariant acc(lvloc(block_of({root})).lv, kq)"] + places(blk)
    invs += [f"invariant {A}", f"invariant ({A}) ==> ({B2} != null) //NONNULL", f"invariant ({A}) ==> ({shp(B2)}) //SHAPE",
             f"invariant ({A}) ==> (0 <= {count}) //PURE", f"invariant ({A}) ==> ((offset_of({B2}) + {count}) <= len(block_of({B2}))) //COUNT",
             f"invariant ({A}) ==> ({q}(!((q0 < 0) || (4 <= q0)))) //BOUND", f"invariant ({A}) ==> ({q}loc({blk}, q0).d_int) //FLAG",
             f"invariant v_s__1 == {appl} //USER"]
    body += ["  " + l for l in invs] + ["  decreases 4 - v_i__2", "{",
             f"  assert !((v_i__2 < 0) || (len({blk}) <= v_i__2)) //IDX", f"  tw := loc({blk}, v_i__2)", "  assert tw.d_int //INIT",
             "  v_s__1 := v_s__1 + tw.v_int"]
    if write is not None:
        body += ["  assert perm(tw.v_int) == write //PERM", f"  tw.v_int := {write}"]
    body += ["  v_i__2 := v_i__2 + 1", f"  assert ({A}) ==> {frame()} //FRAME", "}"]
    body += [f"assert v_s__1 == pf_sum_to__0({B2}, 4) //AFTER"]
    params = "" if local else "p_p__0: Ref"
    fx(name, expect, comment, [SUMF], alloc_sa() if local else [], method("f_f__1", params, pre, post, body, "s == sum_to(a, i) over a member array"))


m_sum_loop("m_sum_loop_sa", "verified", "apply_inv over a local s.a: s == sum_to(s.a, i)", True)
m_sum_loop("m_sum_loop_sa_write_fail", "errors 1 @ USER", "apply_inv twin: the body writes s.a[i] := 100 after adding it", True, write=100)
m_sum_loop("m_sum_loop_sa_past", "errors 1 @ FRAME", "apply_inv twin: the count is 5 at i == 4: the framing row at the body end", True,
           count="((v_i__2 == 4) ? 5 : v_i__2)")
m_sum_loop("m_sum_loop_pa", "verified", "apply_inv over p->a: s == sum_to(p->a, i)", False)
m_sum_loop("m_sum_loop_pa_write_fail", "errors 1 @ USER", "apply_inv twin: the body writes p->a[i] := 100", False, write=100)
m_sum_loop("m_sum_loop_pa_past", "errors 1 @ FRAME", "apply_inv twin over p->a: the count is 5 at i == 4", False,
           count="((v_i__2 == 4) ? 5 : v_i__2)")


# ---- main's own f__wf over a global: no global facts are assumed ----
def main_wf(name, expect, comment, app=True, atom=False):
    m = "f_main__0"
    pf = f"hva_{m}__pf_first__0"
    h = H(m, "GB_g__0")
    rows = []
    wpre = [hv_range("hv_e0_post")]
    if app:
        wpre += wf_hva_range(m, "pf_first__0", 4, states=("post",))
        rows = [f"assert true ==> {'true' if atom else 'false'} //FRAME", f"assert true ==> (({LO} <= 4) && (4 <= {HI}))",
                f"assert true ==> ({shp(BG)}) //SHAPE", "assert true ==> (0 < 4)", f"assert true ==> ({BG} != null)",
                f"assert true ==> ({shp(BG)}) //SHAPE2", "assert true ==> (0 <= 4)",
                f"assert true ==> ((offset_of({BG}) + 4) <= len(block_of({BG}))) //COUNT"]
        d = domain(m, [f"{pf}_post(x0: Ref, x1: Int): Int"])
    else:
        wpre += [rng_fact(h, "post")]
        rows = [fq_frame("true", h, "post", "true" if atom else "false")]
        d = domain(m, ghosts(m, "GB_g__0", states=("post",)))
    fx(name, expect, comment, d, wf(m, "hv_e0_post: Int", wpre, rows))


main_wf("main_app", "errors 1 @ FRAME", "main's ensures with first(g,4): no atom possible: `false` framing row, then the path is dead")
main_wf("main_fq", "errors 1 @ FRAME", "main's ensures with a quantifier over g", app=False)
main_wf("main_app_framed", "errors 2 @ SHAPE COUNT", "HYPOTHETICAL (not reachable): were the framing passed, the pure lines fail for want of len(GB_g)", atom=True)
main_wf("main_fq_framed", "verified", "HYPOTHETICAL: the quantifier's f__wf rows need no len", app=False, atom=True)

# ---- write ----
for name, (expect, comment, body) in FIX.items():
    with open(os.path.join(OUT, name + ".vpr"), "w") as f:
        f.write(f"// expect: {expect}\n// T-S M4.5e3 s4: {comment}\n")
        f.write("// (hand-built fixture of M4.5e3 session 4; not emitted by the tool, not linted; no inhale or assume)\n")
        text = "\n".join(body)
        pre = PRE.replace("  unique function GB_g__0(): Block\n", "  unique function GB_g__0(): Block\n  unique function GB_gs__2(): Block\n") if "GB_gs__2" in text else PRE
        f.write(pre + text + "\n")
print(len(FIX), "fixtures")
