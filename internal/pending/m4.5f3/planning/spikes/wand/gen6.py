from gen import *
FN = """
function cnt(p: Ref): Int
  requires acc(PL_node__0(p), write)
  decreases PL_node__0(p)
{
  (p == null) ? 0 : (unfolding acc(PL_node__0(p), write) in (1 + cnt(loc(member(p, 0), 0).v_ptr_struct_0_node)))
}

predicate PW_node__0(x: Ref) {
  acc(PL_node__0(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))
}

function cntW(x: Ref): Int
  requires acc(PW_node__0(x), write)
{
  unfolding acc(PW_node__0(x), write) in cnt(x)
}
"""
def Wv(a, b, k): return "acc(PW_node__0(%s), write) --* (acc(PW_node__0(%s), write) && (cntW(%s) == (%s + old[lhs](cntW(%s)))))" % (a, b, b, k, a)
def build(name, helper=False, wrong=False):
    after = {
        34: [FN],
        45: ["  var w_h0: Ref", "  var w_prev: Ref", "  var w_k: Int", "  var w_k_old: Int"],
        68: ["  w_h0 := v_n__0", "  w_k := 0", "  fold acc(PW_node__0(v_n__0), write)", "  package " + Wv("v_n__0", "w_h0", "w_k"), "  unfold acc(PW_node__0(v_n__0), write)"] if False else
            ["  w_h0 := v_n__0", "  w_k := 0", "  package " + Wv("v_n__0", "w_h0", "w_k")],
        72: ["    invariant " + Wv("v_n__0", "w_h0", "w_k"), "    invariant v_last__1 == w_k", "    invariant (w_k + cnt(v_n__0)) == old(cnt(p_n__0))"],
        78: ["    w_prev := v_n__0"],
        115: ["    w_k_old := w_k", "    w_k := w_k + %s" % ("2" if wrong else "1"),
              "    package " + Wv("v_n__0", "w_h0", "w_k") + " {",
              "      unfold acc(PW_node__0(v_n__0), write)",
              "      fold acc(PL_node__0(w_prev), write)",
              "      fold acc(PW_node__0(w_prev), write)",
              "      apply " + Wv("w_prev", "w_h0", "w_k_old"), "    }"],
        119: ["  fold acc(PW_node__0(v_n__0), write)", "  apply " + Wv("v_n__0", "w_h0", "w_k"), "  unfold acc(PW_node__0(w_h0), write)"],
    }
    replace = {
        40: ["  ensures " + A("p_n__0"), "  ensures res == cnt(p_n__0)", "  ensures cnt(p_n__0) == old(cnt(p_n__0))"],
        70: [],
        85: ["    v_last__1 := v_last__1 + 1"],
        125: ["  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == p_n__0)"],
    }
    variant(name, after, replace)
build("h_count.vpr")
build("h_count_wrong.vpr", wrong=True)
