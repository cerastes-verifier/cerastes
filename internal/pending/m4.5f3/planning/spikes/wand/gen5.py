from gen import variant
B = "g_tree_base.vpr"
PW = "predicate PW_tree__0(x: Ref) {\n  acc(PL_tree__0(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))\n}\n"
def Wp(a, b): return "acc(PW_tree__0(%s), write) --* acc(PW_tree__0(%s), write)" % (a, b)
def build(name, script_fold=True):
    after = {
        34: ["", PW],
        48: ["  var w_h0: Ref", "  var w_prev: Ref"],
        81: ["  w_h0 := v_t__0", "  package " + Wp("v_t__0", "w_h0")],
        84: ["    invariant " + Wp("v_t__0", "w_h0")],
        90: ["    w_prev := v_t__0"],
        156: ["    package " + Wp("v_t__0", "w_h0") + " {",
              "      unfold acc(PW_tree__0(v_t__0), write)"] +
             (["      fold acc(PL_tree__0(w_prev), write)"] if script_fold else []) +
             ["      fold acc(PW_tree__0(w_prev), write)",
              "      apply " + Wp("w_prev", "w_h0"), "    }"],
        158: ["    assert forperm a: Ref, b: Ref [" + Wp("a", "b") + "] :: (a == v_t__0) && (b == w_h0)"],
        160: ["  fold acc(PW_tree__0(v_t__0), write)", "  apply " + Wp("v_t__0", "w_h0"), "  unfold acc(PW_tree__0(w_h0), write)"],
    }
    variant(name, after, {}, set(), base=B)
build("g_tree_wand.vpr")
build("g_tree_nofold.vpr", script_fold=False)
