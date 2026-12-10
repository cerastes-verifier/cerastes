import copy
from gen import *
def mk(name, mod):
    after, replace = a_main_edits()
    after = copy.deepcopy(after); replace = copy.deepcopy(replace)
    delete = set()
    mod(after, replace, delete)
    variant(name, after, replace, delete)
WROW_FALSE = "  assert forperm a: Ref, b: Ref [" + W("a", "b") + "] :: false"
# a1: no final apply
mk("a1_no_apply.vpr", lambda a, r, d: a.pop(119))
# a1b: no final apply, wand leak row at the end
def a1b(a, r, d):
    a.pop(119); r[125] = r[125] + [WROW_FALSE]
mk("a1b_no_apply_wandrow.vpr", a1b)
# a2: no back-edge package
mk("a2_no_backedge_pkg.vpr", lambda a, r, d: a.pop(115))
# a4: script without the fold
def a4(a, r, d):
    a[115] = [l for l in a[115] if "fold acc" not in l]
mk("a4_no_fold.vpr", a4)
# a_no_lv: wand sides without lv
def nolv(a, r, d):
    def P(x): return "acc(PL_node__0(%s), write)" % x
    a[68] = ["  w_h0 := v_n__0", "  package %s --* %s" % (P("v_n__0"), P("w_h0"))]
    a[72] = ["    invariant %s --* %s" % (P("v_n__0"), P("w_h0"))]
    a[115] = ["    package %s --* %s {" % (P("v_n__0"), P("w_h0")), "      fold acc(PL_node__0(w_prev), write)", "      apply %s --* %s" % (P("w_prev"), P("w_h0")), "    }"]
    a[119] = ["  apply %s --* %s" % (P("v_n__0"), P("w_h0"))]
mk("a_no_lv.vpr", nolv)
# a_pkg_before_move: package between t := next and v_n := t
def before(a, r, d):
    a.pop(78); a.pop(115)
    a[45] = ["  var w_h0: Ref"]
    a[93] = ["    package " + W("t__0", "w_h0") + " {", "      fold acc(PL_node__0(v_n__0), write)", "      apply " + W("v_n__0", "w_h0"), "    }"]
mk("a_pkg_before_move.vpr", before)
# c1: the C test as written (no ensures of the list), final apply kept: leak at the end
def c1(a, r, d):
    a.pop(40); r[125] = ["  assert forperm x: Ref [PL_node__0(x)] :: x == null"]
mk("c1_drop_list.vpr", c1)
# c2: no ensures, no final apply: do the end rows miss the leak?
def c2(a, r, d):
    a.pop(40); a.pop(119); r[125] = ["  assert forperm x: Ref [PL_node__0(x)] :: x == null"]
mk("c2_drop_no_apply.vpr", c2)
# c2w: c2 plus the wand leak row
def c2w(a, r, d):
    c2(a, r, d); r[125] = r[125] + [WROW_FALSE]
mk("c2w_drop_no_apply_wandrow.vpr", c2w)
# aw: a_main plus the wand row at the end (must pass) and a back-edge wand row (must pass)
def aw(a, r, d):
    r[125] = r[125] + [WROW_FALSE]
    a[117] = ["    assert forperm a: Ref, b: Ref [" + W("a", "b") + "] :: (a == v_n__0) && (b == w_h0)"]
mk("aw_main_wandrows.vpr", aw)
# a2w: a2 plus the back-edge wand row (must fail at it if the token row is removed)
def a2w(a, r, d):
    a.pop(115); d.add(116); d.add(117)
    a[115] = ["    assert forperm a: Ref, b: Ref [" + W("a", "b") + "] :: (a == v_n__0) && (b == w_h0)"]
mk("a2w_stale_wand_row.vpr", a2w)
