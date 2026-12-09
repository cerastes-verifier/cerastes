#!/usr/bin/env python3
"""S59 (c): feasibility.  An `assert false` marker after each contract and invariant of (r) and (t), each link null and not.
Every marker must fail (the state is reachable); a marker whose case the contract excludes (`res != null`) is a CONTROL: it
must verify (reported separately)."""

from lib import *
import gen_r
import gen_t

FAIL = []   # marker names expected to fail
CTRL = []   # marker names expected to verify (the contract excludes the case)


def mk(m, name, cond, control=False):
    (CTRL if control else FAIL).append(name)
    m.add(f"if ({cond}) {{", f"  assert false //@{name}", "}")


_N = [0]


def grouped(fn):
    """a marker group runs in a branch no execution is forced into (a fresh Bool): the cases partition the states, so the markers
    would otherwise leave nothing for the code after them (a failed `assert false` ends its path)"""
    def wrapper(m, *a, **k):
        _N[0] += 1
        fz = m.var(f"fz__{_N[0]}", "Bool")
        m.sub(f"if ({fz}) {{", lambda: fn(m, *a, **k))
    return wrapper


@grouped
def unit_cases(m, v, tag, null_control=False, unfold=True):
    """markers for a nullable unit over v: v null; v non-null with each of left/right null or not"""
    mk(m, f"{tag}_null", f"{v} == null", control=null_control)

    def inner():
        if unfold:
            m.add(unfold_ins(v))
        for nm, c0, c1 in (("ll", "==", "=="), ("ln", "==", "!="), ("nl", "!=", "=="), ("nn", "!=", "!=")):
            mk(m, f"{tag}_{nm}", f"({cv(v, 0)} {c0} null) && ({cv(v, 1)} {c1} null)")
    m.sub(f"if ({v} != null) {{", inner)


@grouped
def link_cases(m, v, tag):
    """markers for a node under a site (its cells are held): each link null and not"""
    for nm, c0, c1 in (("ll", "==", "=="), ("ln", "==", "!="), ("nl", "!=", "=="), ("nn", "!=", "!=")):
        mk(m, f"{tag}_{nm}", f"({cv(v, 0)} {c0} null) && ({cv(v, 1)} {c1} null)")


@grouped
def pair_cases(m, a, b, tag):
    for nm, ca, cb in (("nn_", "==", "=="), ("n_x", "==", "!="), ("x_n", "!=", "=="), ("xx", "!=", "!=")):
        mk(m, f"{tag}_{nm.replace('_', '')}", f"({a} {ca} null) && ({b} {cb} null)")


def shell(src, name, params=None, rets=None, reqs=None, enss=None, dec="", structs=""):
    # the same parameters and requires; no results, no ensures (the marker methods end open)
    return M(name, params if params is not None else src.params, [],
             reqs=reqs if reqs is not None else src.reqs, enss=[], dec=dec,
             comment="", structs=(structs or src.structs).replace(" res=struct_0_tree", ""))


def r_fixture():
    ins, con, dis = gen_r.tree_insert(), gen_r.tree_contains(), gen_r.tree_dispose()
    f = Fixture("s59_c_r_feasible_fail.vpr",
                ["S59 (c) feasibility of the contracts of (r): after each requires (a marker per link case), after each call that receives a unit (tree_insert's result, tree_contains's returned tree), at the descend loop's body start and after the loop. `if (case) { assert false }`: each marker must fail (the case is reachable); the markers named *_null after tree_insert are controls (the ensures says r != NULL): they must verify."],
                [])
    f.add(trusted())
    for m in (ins, con, dis):
        f.add(m.render(decl=True) + [""])
    methods = []
    # after each requires
    for src, tag in ((ins, "insreq"), (con, "conreq"), (dis, "disreq")):
        m = shell(src, f"f_c_{tag}__20", dec="", structs=src.structs)
        m.var("v_x", "Int")
        unit_cases(m, "p_t", tag)
        m.add("goto l_end")
        m.add("assert false", "label l_end")  # the exit is left open: the leak rows are not the point here
        methods.append(m)
    # after the call to insert: the result's unit
    m = M("f_c_insert_call__21", [("p_t", "Ref")], [], reqs=[wfs("p_t"), unit("p_t")], structs="p_t=struct_0_tree")
    m.var("v_r")
    m.add(fod("p_t", "call"))
    tt = m.tmp()
    m.add(f"{tt} := {gen_r.INSERT}(p_t, 7)", f"assert ({tt} != null) ==> (perm({LV(tt)}) > none)", f"v_r := {tt}")
    unit_cases(m, "v_r", "insres", null_control=True)
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    # after the call to contains: the unit is back
    m = M("f_c_contains_call__22", [("p_t", "Ref")], [], reqs=[wfs("p_t"), unit("p_t")], structs="p_t=struct_0_tree")
    m.var("v_in", "Int")
    m.add(fod("p_t", "call"))
    m.add(f"v_in := {gen_r.CONTAINS}(p_t, 7)")
    unit_cases(m, "p_t", "conres")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    # after the call to dispose: nothing is received; the plain marker
    m = M("f_c_dispose_call__23", [("p_t", "Ref")], [], reqs=[wfs("p_t"), unit("p_t")], structs="p_t=struct_0_tree")
    m.add(fod("p_t", "call"))
    m.add(f"{gen_r.DISPOSE}(p_t)")
    mk(m, "disres", "true")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    # the loop: body start, after the loop
    m = M("f_c_descend_loop__24", [("p_t", "Ref")], [], reqs=[wfs("p_t"), unit("p_t")], structs="p_t=struct_0_tree")
    m.var("v_t")
    m.add("v_t := p_t")
    m.add(fod("v_t", "loop entry"))

    def loop():
        unit_cases(m, "v_t", "loopbody")
        m.add("goto l_brk__1")
    m.sub(f"while (true)\n  invariant {wfs('v_t')}\n  invariant {unit('v_t')}\n  decreases {PRED}(v_t)\n{{", loop)
    m.add("label l_brk__1")
    unit_cases(m, "v_t", "loopafter")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    for mm in methods:
        f.add(mm.render() + [""])
    f.expects = [(n, "assert:assertion.false") for n in FAIL]
    f.write()
    return list(FAIL), list(CTRL)


def t_fixture():
    FAIL.clear()
    CTRL.clear()
    leaf, use, lsite = gen_t.make_leaf(), gen_t.site_use(), gen_t.leaf_site()
    two = gen_t.two()
    f = Fixture("s59_c_t_feasible_fail.vpr",
                ["S59 (c) feasibility of the contracts of (t): after the site's requires (each link null and not), after each call that receives a site or units (make_leaf's result, leaf_site's result, site_use's give-back, two's give-back), in two's requires (each of a, b null and not), in the loop invariant of two_loop (body start, after the loop). Each marker must fail (reachable); make_leaf's *_null marker is a control (the ensures says res != NULL): it must verify."],
                [])
    f.add(trusted())
    for m in (leaf, use, lsite, two):
        f.add(m.render(decl=True) + [""])
    f.add(gen_r.tree_dispose().render() + [""])
    methods = []
    # site_use's requires
    m = shell(use, "f_c_sitereq__30")
    link_cases(m, "p_a", "sitereq")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    # make_leaf's result
    m = M("f_c_leaf_call__31", [], [], structs="")
    m.var("v_r")
    tt = m.tmp()
    m.add(f"{tt} := {gen_t.MAKE_LEAF}(3)", f"assert ({tt} != null) ==> (perm({LV(tt)}) > none)", f"v_r := {tt}")
    unit_cases(m, "v_r", "leafres", null_control=True)
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    # leaf_site's result and site_use's give-back
    m = M("f_c_site_call__32", [], [], structs="")
    m.var("v_r")
    tt = m.tmp()
    m.add(f"{tt} := {gen_t.LEAF_SITE}(3)", f"assert ({tt} != null) ==> (perm({LV(tt)}) > none)", f"v_r := {tt}")
    link_cases(m, "v_r", "sitecall")
    m.add(f"assert {wfs('v_r')}")
    m.add(site_hand_over("v_r", "call"))
    m.add(f"{gen_t.SITE_USE}(v_r)")
    link_cases(m, "v_r", "siteback")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    # two's requires; two's give-back
    m = shell(two, "f_c_tworeq__33")
    pair_cases(m, "p_a", "p_b", "tworeq")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    m = M("f_c_two_call__34", [("p_a", "Ref"), ("p_b", "Ref")], [], reqs=two.reqs, structs=two.structs)
    m.add(two_units("p_a", "p_b", "call"))
    m.add(f"{gen_t.TWO}(p_a, p_b)")
    pair_cases(m, "p_a", "p_b", "twoback")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    # two_loop's invariant
    m = M("f_c_two_loop__35", [("p_a", "Ref"), ("p_b", "Ref"), ("p_i", "Int")], [],
          reqs=[rng("p_i"), "0 <= p_i"] + two.reqs, structs=two.structs)
    for n in ("v_a", "v_b"):
        m.var(n)
    m.var("v_i", "Int")
    m.add("v_i := p_i", "v_a := p_a", "v_b := p_b")
    m.add(two_units("v_a", "v_b", "loop entry"))

    def loop():
        pair_cases(m, "v_a", "v_b", "loopbody2")
        m.add("goto l_brk__1")
    m.sub(f"while (true)\n  invariant {rng('v_i')} && (0 <= v_i)\n  invariant {wfs('v_a')}\n  invariant {wfs('v_b')}\n  invariant {unit('v_a')}\n  invariant {unit('v_b')}\n  decreases v_i\n{{", loop)
    m.add("label l_brk__1")
    pair_cases(m, "v_a", "v_b", "loopafter2")
    m.add("goto l_end", "assert false", "label l_end")
    methods.append(m)
    for mm in methods:
        f.add(mm.render() + [""])
    f.expects = [(n, "assert:assertion.false") for n in FAIL]
    f.write()
    return list(FAIL), list(CTRL)


if __name__ == "__main__":
    rf, rc = r_fixture()
    tf, tc = t_fixture()
    print(len(rf), "r markers,", len(rc), "controls;", len(tf), "t markers,", len(tc), "controls")
    print("controls:", rc, tc)
