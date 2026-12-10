from gen import *
from gen3 import edits, Wp
import gen6
# 1. a kept "walk" that does not advance: the body after the exit test is removed; must report termination
a, r = edits(backedge=False)
variant("t_noadvance.vpr", a, r, set(range(79, 114)))
# 2. vacuity: assert false right after the back-edge package of p_main; must fail
a, r = edits()
a[115] = a[115] + ["    assert false"]
variant("t_vacuity.vpr", a, r)
# 3. the value-carrying wand (h_count's shape): no ensures, no final apply
def Wv(a, b, k): return gen6.Wv(a, b, k)
def hc(name, row):
    after = {
        34: [gen6.FN],
        45: ["  var w_h0: Ref", "  var w_prev: Ref", "  var w_k: Int", "  var w_k_old: Int"],
        68: ["  w_h0 := v_n__0", "  w_k := 0", "  package " + Wv("v_n__0", "w_h0", "w_k")],
        72: ["    invariant " + Wv("v_n__0", "w_h0", "w_k"), "    invariant v_last__1 == w_k"],
        78: ["    w_prev := v_n__0"],
        115: ["    w_k_old := w_k", "    w_k := w_k + 1",
              "    package " + Wv("v_n__0", "w_h0", "w_k") + " {",
              "      unfold acc(PW_node__0(v_n__0), write)", "      fold acc(PL_node__0(w_prev), write)",
              "      fold acc(PW_node__0(w_prev), write)", "      apply " + Wv("w_prev", "w_h0", "w_k_old"), "    }"],
    }
    replace = {40: [], 70: [], 85: ["    v_last__1 := v_last__1 + 1"],
               125: ["  assert forperm x: Ref [PL_node__0(x)] :: x == null"] + row}
    variant(name, after, replace)
hc("hv_noapply_norow.vpr", [])
hc("hv_noapply_row3.vpr", ["  assert forperm a: Ref, b: Ref, k: Int [" + Wv("a", "b", "k") + "] :: false"])
hc("hv_noapply_rowperm.vpr", ["  assert perm(" + Wv("v_n__0", "w_h0", "w_k") + ") == none"])
