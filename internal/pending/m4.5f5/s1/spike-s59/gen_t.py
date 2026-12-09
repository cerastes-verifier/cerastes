#!/usr/bin/env python3
"""S59 (t): the tree as data: leaf, sibling row, a site over a tree node at a call and a return (item 6), two empty trees."""

from lib import *
import gen_r
from gen_r import tree_dispose, brk_cond, ret_result, finish

MAKE_LEAF, MAKE_NODE1, MAKE_NODE2 = "f_make_leaf__1", "f_make_node1__2", "f_make_node2__3"
SITE_USE, LEAF_SITE, SITE_CALLER, SITE_NODE = "f_site_use__4", "f_leaf_site__5", "f_site_caller__6", "f_site_node__7"
TWO = "f_two__8"


def make_leaf(name=MAKE_LEAF):
    m = M(name, [("p_v", "Int")], [("res", "Ref")], reqs=[rng("p_v")],
          enss=[wfs("res"), unit("res"), "res != null"], dec="",
          comment="C/C++ function `make_leaf` (a leaf: both links stored NULL, folded at the return: two empty instances)", structs="res=struct_0_tree")
    m.var("v_n")
    m.malloc("v_n")
    m.store_ptr("v_n", 0, "null")
    m.store_ptr("v_n", 1, "null")
    m.store_int("v_n", "p_v")
    ret_result(m, "v_n")
    finish(m, ["res"])
    return m


def make_node(name, two_children, drop_sibling=False, fold_mark=None, sib_mark=None, alias=False):
    """a node over children made by callers: `requires unit(l) [&& unit(r)]`"""
    params = [("p_l", "Ref")] + ([("p_r", "Ref")] if two_children else [])
    reqs = [wfs("p_l")] + ([wfs("p_r")] if two_children else []) + [unit("p_l")] + ([unit("p_r")] if two_children else [])
    m = M(name, params, [("res", "Ref")], reqs=reqs, enss=[wfs("res"), unit("res"), "res != null"], dec="",
          comment=f"C/C++ function `{name}` (a node over {'two children' if two_children else 'one child'}; the return folds it on demand, sibling row {'omitted' if drop_sibling else 'in'})",
          structs="p_l=struct_0_tree" + (" p_r=struct_0_tree" if two_children else "") + " res=struct_0_tree")
    m.var("v_n")
    m.malloc("v_n")
    m.store_ptr("v_n", 0, "p_l")
    m.store_ptr("v_n", 1, "p_r" if two_children else "null")
    m.store_int("v_n", "0")
    m.copy_ptr("res", "v_n")
    m.add(f"assert {wfs('res')}")
    m.add(fod("res", "return", sibling=not drop_sibling, mark=sib_mark, fold_mark=fold_mark))
    m.add("assert res != null", "goto l_end")
    finish(m, ["res"])
    return m


def dup_node(name="f_dup__9", drop_sibling=False, sib_mark=None, fold_mark=None):
    """left == right != null: one child stored twice"""
    m = M(name, [("p_v", "Int")], [("res", "Ref")], reqs=[rng("p_v")], enss=[wfs("res"), unit("res"), "res != null"], dec="",
          comment="twin: `n->left = m; n->right = m;` for a folded leaf m: the stores pass (m's unit is held), the fold on demand at the return meets left == right != null",
          structs="res=struct_0_tree")
    m.var("v_m")
    m.var("v_n")
    t = m.tmp()
    m.add(f"{t} := {MAKE_LEAF}(p_v)", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_m := {t}")
    m.malloc("v_n")
    m.store_ptr("v_n", 0, "v_m")
    m.store_ptr("v_n", 1, "v_m")
    m.store_int("v_n", "0")
    m.copy_ptr("res", "v_n")
    m.add(f"assert {wfs('res')}")
    m.add(fod("res", "return", sibling=not drop_sibling, mark=sib_mark, fold_mark=fold_mark))
    m.add("assert res != null", "goto l_end")
    finish(m, ["res"])
    return m


def site_use(name=SITE_USE):
    m = M(name, [("p_a", "Ref")], [], reqs=site_contract("p_a"), enss=site_contract("p_a"), dec="",
          comment="C/C++ function `site_use` (requires and ensures cerastes_owns_block(a): the node's block and the two trees its links own; the return hands over the site, both units, the pair row)",
          structs="p_a=struct_0_tree")
    m.var("v_a")
    m.add("v_a := p_a")
    m.add(site_hand_over("p_a", "return"))
    site_exm(m, "p_a")
    m.add("goto l_end", "assert false", "label l_end", site_leaks("p_a"))
    return m


def leaf_site(name=LEAF_SITE, alias=False, pair_mark=None):
    m = M(name, [("p_v", "Int")], [("res", "Ref")], reqs=[rng("p_v")], enss=site_contract("res"), dec="",
          comment=("twin: `n->left = m; n->right = m;` then `return n` under the site: a == b != null at the return's pair row" if alias else
                   "C/C++ function `leaf_site` (a leaf handed over under a block site at the return: two empty trees, item 6)"),
          structs="res=struct_0_tree")
    m.var("v_n")
    m.var("v_m")
    if alias:
        t = m.tmp()
        m.add(f"{t} := {MAKE_LEAF}(p_v)", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_m := {t}")
    m.malloc("v_n")
    if alias:
        m.store_ptr("v_n", 0, "v_m")
        m.store_ptr("v_n", 1, "v_m")
    else:
        m.store_ptr("v_n", 0, "null")
        m.store_ptr("v_n", 1, "null")
    m.store_int("v_n", "p_v")
    m.copy_ptr("res", "v_n")
    m.add(site_hand_over("res", "return", pair_mark=pair_mark))
    site_exm(m, "res")
    m.add("goto l_end", "assert false", "label l_end", site_leaks("res"))
    return m


def site_caller(name=SITE_CALLER):
    m = M(name, [("p_v", "Int")], [("res", "Ref")], reqs=[rng("p_v")], enss=site_contract("res"), dec="",
          comment="C/C++ function `site_caller` (a leaf from leaf_site handed to site_use at a call, then handed on at the return)",
          structs="res=struct_0_tree")
    m.var("v_r")
    t = m.tmp()
    m.add(f"{t} := {LEAF_SITE}(p_v)", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_r := {t}")
    m.add(f"assert {wfs('v_r')}")
    m.add(site_hand_over("v_r", "call"))
    m.add(f"{SITE_USE}(v_r)")
    m.copy_ptr("res", "v_r")
    m.add(site_hand_over("res", "return"))
    site_exm(m, "res")
    m.add("goto l_end", "assert false", "label l_end", site_leaks("res"))
    return m


def site_node(name=SITE_NODE, alias=False, pair_mark=None):
    """two distinct non-null children, or (alias) one child twice, handed to site_use at a call"""
    m = M(name, [("p_v", "Int")], [("res", "Ref")], reqs=[rng("p_v")], enss=site_contract("res"), dec="",
          comment=("twin: `n->left = m; n->right = m;` then `site_use(n)`: a == b != null at the call's pair row" if alias else
                   "C/C++ function `site_node` (a node with two distinct non-null children handed to site_use at a call and on at the return)"),
          structs="res=struct_0_tree")
    for n in ("v_n", "v_m", "v_k"):
        m.var(n)
    t = m.tmp()
    m.add(f"{t} := {MAKE_LEAF}(p_v)", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_m := {t}")
    if not alias:
        t = m.tmp()
        m.add(f"{t} := {MAKE_LEAF}(p_v)", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_k := {t}")
    m.malloc("v_n")
    m.store_ptr("v_n", 0, "v_m")
    m.store_ptr("v_n", 1, "v_m" if alias else "v_k")
    m.store_int("v_n", "p_v")
    m.add(f"assert {wfs('v_n')}")
    m.add(site_hand_over("v_n", "call", pair_mark=pair_mark))
    m.add(f"{SITE_USE}(v_n)")
    m.copy_ptr("res", "v_n")
    m.add(site_hand_over("res", "return"))
    site_exm(m, "res")
    m.add("goto l_end", "assert false", "label l_end", site_leaks("res"))
    return m


# ---- two instances in one clause list

def two(name=TWO, ret_pair_mark=None):
    m = M(name, [("p_a", "Ref"), ("p_b", "Ref")], [], reqs=[wfs("p_a"), wfs("p_b"), unit("p_a"), unit("p_b")],
          enss=[unit("p_a"), unit("p_b")], dec="",
          comment="C/C++ function `two` (requires and ensures cerastes_owns_block(a) and cerastes_owns_block(b) as instances: two trees that may both be empty)",
          structs="p_a=struct_0_tree p_b=struct_0_tree")
    m.add(f"assert {wfs('p_a')}", f"assert {wfs('p_b')}")
    m.add(two_units("p_a", "p_b", "return", pair_mark=ret_pair_mark))
    m.add("goto l_end")
    finish(m, ["p_a", "p_b"])
    return m


def two_caller(name="f_two_caller__10", null_fold=True, kind="empty", pair_mark=None, call_mark=None):
    m = M(name, [("p_t", "Ref")] if kind == "alias" else [], [],
          reqs=[wfs("p_t"), unit("p_t")] if kind == "alias" else [], enss=[], dec="",
          comment={"empty": "C/C++ function `two_caller` (two empty trees at one call: a = NULL, b = NULL; and again after the call)",
                   "alias": "twin: `two(t, t)`: a == b != null at the call's pair row",
                   "nofold": "twin: two empty trees at one call without the second instance's own empty instance: Viper's exhale finds one unit for two"}[kind],
          structs="p_t=struct_0_tree" if kind == "alias" else "")
    m.var("v_a")
    m.var("v_b")
    if kind == "alias":
        m.add("v_a := p_t", "v_b := p_t")
    else:
        m.add("v_a := null", "v_b := null")
    m.add(f"assert {wfs('v_a')}", f"assert {wfs('v_b')}")
    if pair_mark == "NOROW":
        m.add(fod("v_a", "call") + fod("v_b", "call", second=True))
    else:
        m.add(two_units("v_a", "v_b", "call", pair_mark=pair_mark, null_fold=null_fold))
    m.add(f"{TWO}(v_a, v_b)" + (f" //@{call_mark}" if call_mark else ""))
    if kind == "empty":
        m.add(two_units("v_a", "v_b", "call", null_fold=null_fold))
        m.add(f"{TWO}(v_a, v_b)")
    m.add("goto l_end")
    finish(m, [])
    return m


def two_nonnull(name="f_two_nonnull__11"):
    m = M(name, [], [], reqs=[], enss=[], dec="",
          comment="C/C++ function `two_nonnull` (two distinct leaves at one call: the pair row holds, the null fold is not taken)", structs="")
    for n in ("v_a", "v_b"):
        m.var(n)
    for v in ("v_a", "v_b"):
        t = m.tmp()
        m.add(f"{t} := {MAKE_LEAF}(1)", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"{v} := {t}")
    m.add(two_units("v_a", "v_b", "call"))
    m.add(f"{TWO}(v_a, v_b)")
    # the two trees are handed back by two's ensures; dispose both
    m.add(fod("v_a", "call"), f"{gen_r.DISPOSE}(v_a)", fod("v_b", "call"), f"{gen_r.DISPOSE}(v_b)")
    m.add("goto l_end")
    finish(m, [])
    return m


def two_mixed(name="f_two_mixed__16"):
    m = M(name, [], [], reqs=[], enss=[], dec="",
          comment="C/C++ function `two_mixed` (a leaf and an empty tree at one call, each way round: the null fold of the second instance is taken for the empty one only)", structs="")
    for n in ("v_a", "v_b"):
        m.var(n)
    for first_empty in (False, True):
        t = m.tmp()
        m.add(f"{t} := {MAKE_LEAF}(1)", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_a := {t}" if not first_empty else f"v_b := {t}")
        m.add("v_b := null" if not first_empty else "v_a := null")
        m.add(two_units("v_a", "v_b", "call"))
        m.add(f"{TWO}(v_a, v_b)")
        m.add(fod("v_a", "call"), f"{gen_r.DISPOSE}(v_a)", fod("v_b", "call"), f"{gen_r.DISPOSE}(v_b)")
    m.add("goto l_end")
    finish(m, [])
    return m


def two_loop(name="f_two_loop__12", mode="empty", pair_mark=None):
    """two instances in one loop invariant.  empty: a = b = NULL.  alias_entry: a = b = t at the entry, b := NULL in the body."""
    alias = mode == "alias_entry"
    params = [("p_i", "Int")] + ([("p_t", "Ref")] if alias else [])
    reqs = [rng("p_i"), "0 <= p_i"] + ([wfs("p_t"), unit("p_t")] if alias else [])
    m = M(name, params, [], reqs=reqs, enss=[], dec="",
          comment=("twin: `a = t; b = t;` before a loop whose invariant holds both: a == b != null at the loop entry's pair row (the body disposes b's tree and sets b = NULL, so the back edge is fine)" if alias else
                   "C/C++ function `two_loop` (two empty trees in one loop invariant, at the entry and the back edge; then both disposed)"),
          structs="p_t=struct_0_tree" if alias else "")
    for n in ("v_a", "v_b"):
        m.var(n)
    m.var("v_i", "Int")
    m.add("v_i := p_i")
    if alias:
        m.add("v_a := p_t", "v_b := p_t")
    else:
        m.add("v_a := null", "v_b := null")
    m.add(two_units("v_a", "v_b", "loop entry", pair_mark=pair_mark))

    def loop():
        m.add("if (!(((v_i > 0) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}")
        m.add("v_i := v_i - 1")
        if alias:
            m.add(fod("v_b", "call"), f"{gen_r.DISPOSE}(v_b)")
            m.add("v_b := null")
        m.add(two_units("v_a", "v_b", "back edge"))
        m.add(leak_rows(["v_a", "v_b"]))
    m.sub(f"while (true)\n  invariant {rng('v_i')} && (0 <= v_i)\n  invariant {wfs('v_a')}\n  invariant {wfs('v_b')}\n  invariant {unit('v_a')}\n  invariant {unit('v_b')}\n  decreases v_i\n{{", loop)
    m.add("label l_brk__1")
    m.add(fod("v_a", "call"), f"{gen_r.DISPOSE}(v_a)", fod("v_b", "call"), f"{gen_r.DISPOSE}(v_b)")
    m.add("goto l_end")
    finish(m, [])
    return m


def two_ret_alias(name="f_pair_ret__13", pair_mark=None):
    m = M(name, [("p_t", "Ref")], [("res", "Ref")], reqs=[wfs("p_t"), unit("p_t")],
          enss=[wfs("res"), unit("p_t"), unit("res")], dec="",
          comment="twin: `return t;` under an ensures that holds the tree t and the tree the result owns: a == b != null at the return's pair row",
          structs="p_t=struct_0_tree res=struct_0_tree")
    m.add("res := p_t")
    m.add(f"assert {wfs('res')}")
    m.add(two_units("p_t", "res", "return", pair_mark=pair_mark))
    m.add("goto l_end")
    finish(m, ["p_t", "res"])
    return m


def build():
    def fx(fname, desc, methods, expects=(), extra=()):
        f = Fixture(fname, desc, expects)
        f.add(trusted())
        for m in list(extra) + list(methods):
            f.add(m.render() + [""])
        f.write()

    dispose = tree_dispose()
    fx("s59_t_leaf.vpr",
       ["S59 (t) the tree as data: a leaf folded (two empty instances at the return), a node over one child, a node over two distinct children (the sibling row holds from the two units' liveness cells), a caller that builds and disposes. Expected: verified."],
       [make_leaf(), make_node(MAKE_NODE1, False), make_node(MAKE_NODE2, True), dispose], extra=[])
    fx("s59_t_sibling_fail.vpr",
       ["S59 (t) twin: left == right != null (one folded leaf stored in both links). Expected: the sibling row of the fold on demand at the return (permission), alone."],
       [make_leaf(), dup_node(sib_mark="SIB")], expects=[("SIB", "assert:assertion.false")])
    fx("s59_t_sibling_row_dropped_fail.vpr",
       ["S59 (t) contrast: the same program with the sibling row left out of the fold on demand. Expected: Viper's own fold fails (fold:insufficient.permission or an internal error), not a user row: shows the row is needed."],
       [make_leaf(), dup_node(drop_sibling=True, fold_mark="FOLD")],
       expects=[("FOLD", "fold:insufficient.permission")])
    fx("s59_t_site.vpr",
       ["S59 (t) a block site over a tree node (requires and ensures cerastes_owns_block(a)) at a call and at a return under item 6: a leaf (two empty instances: the second makes its own empty instance), a node with two distinct non-null children. Expected: verified."],
       [make_leaf(), site_use(), leaf_site(), site_caller(), site_node()])
    fx("s59_t_site_alias_call_fail.vpr",
       ["S59 (t) twin: site_use(n) with n->left == n->right != null. Expected: the pair row of the call (permission) alone."],
       [make_leaf(), site_use(), site_node(alias=True, pair_mark="PAIR")], expects=[("PAIR", "assert:assertion.false")])
    fx("s59_t_site_alias_ret_fail.vpr",
       ["S59 (t) twin: a result node whose links are one tree, handed over under a site at the return. Expected: the pair row of the return (permission) alone."],
       [make_leaf(), leaf_site("f_leaf_site__5", alias=True, pair_mark="PAIR")], expects=[("PAIR", "assert:assertion.false")])
    fx("s59_t_two_empty.vpr",
       ["S59 (t) two instances in one clause list that may both be empty (item 6): at one call (a = b = NULL; two distinct leaves), at a return (two's ensures, reached with both null), in one loop invariant (a = b = NULL, then both disposed). Expected: verified."],
       [make_leaf(), dispose, two(), two_caller(), two_nonnull(), two_mixed(), two_loop()])
    fx("s59_t_pair_call_fail.vpr",
       ["S59 (t) twin: two(t, t) with t != null. Expected: the pair row of the call (permission) alone."],
       [dispose, two(), two_caller(name="f_pair_call__14", kind="alias", pair_mark="PAIR")], expects=[("PAIR", "assert:assertion.false")])
    fx("s59_t_pair_call_norow_fail.vpr",
       ["S59 (t) contrast: two(t, t) with the pair row left out. Expected: Viper's own exhale of the callee's requires fails (one unit held for two): an error at the call, not a user row: shows the row is the user's error and Viper's exhale stands behind it."],
       [dispose, two(), two_caller(name="f_pair_call__14", kind="alias", pair_mark="NOROW", call_mark="CALL")], expects=[("CALL", "precondition:insufficient.permission")])
    fx("s59_t_pair_ret_fail.vpr",
       ["S59 (t) twin: `return t;` under ensures unit(t) and unit(result). Expected: the pair row of the return (permission) alone."],
       [two_ret_alias(pair_mark="PAIR")], expects=[("PAIR", "assert:assertion.false")])
    fx("s59_t_pair_loop_fail.vpr",
       ["S59 (t) twin: a = t; b = t before a loop whose invariant holds both. Expected: the pair row of the loop entry (permission) alone."],
       [dispose, two_loop(name="f_pair_loop__15", mode="alias_entry", pair_mark="PAIR")], expects=[("PAIR", "assert:assertion.false")])
    fx("s59_t_two_empty_nonullfold_fail.vpr",
       ["S59 (t) contrast: two empty trees at one call without the second instance's own empty instance (the null fold of item 6 left out). Expected: Viper's exhale finds one unit for two: an error at the call."],
       [make_leaf(), dispose, two(), two_caller(name="f_two_caller__10", kind="nofold", null_fold=False, call_mark="CALL")],
       expects=[("CALL", "precondition:insufficient.permission")])


if __name__ == "__main__":
    build()
