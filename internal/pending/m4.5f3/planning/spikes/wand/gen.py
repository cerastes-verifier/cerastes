import sys
BASE = "base/own_list_loop_walk_keeps.vpr"  # run from this directory
def A(x):
    return "(acc(PL_node__0(%s), write) && ((%s != null) ==> acc(lvloc(block_of(%s)).lv, write)))" % (x, x, x)
def W(a, b):
    return "%s --* %s" % (A(a), A(b))
def variant(name, after=None, replace=None, delete=None, base=BASE):
    lines = open(base).read().split("\n")
    out = []
    after = after or {}; replace = replace or {}; delete = delete or set()
    for i, l in enumerate(lines, 1):
        if i in replace:
            out.extend(replace[i])
        elif i not in delete:
            out.append(l)
        if i in after:
            out.extend(after[i])
    open(name, "w").write("\n".join(out))
def a_main_edits():
    after = {
        40: ["  ensures " + A("p_n__0")],
        45: ["  var w_h0: Ref", "  var w_prev: Ref"],
        68: ["  w_h0 := v_n__0", "  package " + W("v_n__0", "w_h0")],
        72: ["    invariant " + W("v_n__0", "w_h0")],
        78: ["    w_prev := v_n__0"],
        115: ["    package " + W("v_n__0", "w_h0") + " {", "      fold acc(PL_node__0(w_prev), write)", "      apply " + W("w_prev", "w_h0"), "    }"],
        119: ["  apply " + W("v_n__0", "w_h0")],
    }
    replace = {125: ["  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == p_n__0)"]}
    return after, replace
if __name__ == "__main__":
    after, replace = a_main_edits()
    variant("a_main.vpr", after, replace)
