import copy
from gen import *
PW = "predicate PW_node__0(x: Ref) {\n  acc(PL_node__0(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))\n}\n"
def Wp(a, b): return "acc(PW_node__0(%s), write) --* acc(PW_node__0(%s), write)" % (a, b)
def edits(ensures=True, final_apply=True, backedge=True, endrow=True, berow=True, write=False):
    after = {
        34: ["", PW],
        45: ["  var w_h0: Ref", "  var w_prev: Ref"],
        68: ["  w_h0 := v_n__0", "  package " + Wp("v_n__0", "w_h0")],
        72: ["    invariant " + Wp("v_n__0", "w_h0")],
        78: ["    w_prev := v_n__0"],
    }
    if ensures: after[40] = ["  ensures " + A("p_n__0")]
    be = []
    if backedge:
        be += ["    package " + Wp("v_n__0", "w_h0") + " {",
               "      unfold acc(PW_node__0(v_n__0), write)",
               "      fold acc(PL_node__0(w_prev), write)",
               "      fold acc(PW_node__0(w_prev), write)",
               "      apply " + Wp("w_prev", "w_h0"), "    }"]
    after[115] = be
    if berow:
        after[117] = ["    assert forperm a: Ref, b: Ref [" + Wp("a", "b") + "] :: (a == v_n__0) && (b == w_h0)"]
    if final_apply:
        after[119] = ["  fold acc(PW_node__0(v_n__0), write)", "  apply " + Wp("v_n__0", "w_h0"), "  unfold acc(PW_node__0(w_h0), write)"]
    if write:
        after[81] = ["    loc(member(v_n__0, 1), 0).v_int := 0"]
    end = ["  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == p_n__0)" if ensures else "  assert forperm x: Ref [PL_node__0(x)] :: x == null"]
    if endrow:
        end += ["  assert forperm a: Ref, b: Ref [" + Wp("a", "b") + "] :: false", "  assert forperm x: Ref [PW_node__0(x)] :: false"]
    replace = {125: end}
    return after, replace
def mk(name, **kw):
    a, r = edits(**kw); variant(name, a, r)
mk("p_main.vpr")                                   # must verify
mk("p_no_apply_noens.vpr", ensures=False, final_apply=False)   # must FAIL at the wand row (the leak the token rows miss)
mk("p_no_backedge.vpr", backedge=False)            # must fail
mk("p_write.vpr", write=True)                      # (b) a write into each node, kept
