#!/usr/bin/env python3
"""S59 (r): recursion over a tree.  Builders for (T)'s three functions as methods with `decreases PL(t)`, a descend loop,
main, and the twins."""

from lib import *

INSERT, CONTAINS, DISPOSE, DESCEND, MAIN = "f_tree_insert__1", "f_tree_contains__2", "f_tree_dispose__3", "f_tree_descend__4", "f_main__5"
INTR = ("// C/C++ function")


def brk_cond(m, cond_expr):
    return f"((({cond_expr}) ? 1 : 0) != 0)"


def ret_result(m, val):
    """`return val;` for a function whose ensures is wf, the unit over `res`, `res != null`"""
    m.copy_ptr("res", val)
    m.add(f"assert {wfs('res')}")
    m.add(fod("res", "return"))
    m.add("assert res != null")
    m.add("goto l_end")


def ret_param_unit(m, a):
    """`return;` / `return x;` for an ensures that holds the unit over the parameter `a` (the entry value)"""
    m.add(f"assert {wfs(a)}")
    m.add(fod(a, "return"))
    m.add("goto l_end")


def finish(m, exempt):
    m.add("assert false", "label l_end", leak_rows(exempt))


def tree_insert(name=INSERT, rec_arg_mode="local"):
    m = M(name, [("p_t", "Ref"), ("p_v", "Int")], [("res", "Ref")],
          reqs=[rng("p_v"), wfs("p_t"), unit("p_t")],
          enss=[wfs("res"), unit("res"), "res != null"], dec=f"{PRED}(p_t)",
          comment="C/C++ function `tree_insert` (a method with `decreases PL(t)`: the recursion over the tree, record 0073 item 10)",
          structs="p_t=struct_0_tree res=struct_0_tree")
    for n in ("v_t", "v_n", "v_l", "v_r", "v_a", "v_b"):
        m.var(n)
    m.var("v_v", "Int")
    m.var("v_x", "Int")
    m.add("v_t := p_t", "v_v := p_v")

    def leaf():
        m.malloc("v_n")
        m.store_ptr("v_n", 0, "null")
        m.store_ptr("v_n", 1, "null")
        m.store_int("v_n", "v_v")
        ret_result(m, "v_n")

    def branch(link, local):
        # t->link = tree_insert(t->link, v);  (item 11: a local takes t->link, the call, then the store)
        def body():
            m.add(unfold_ins("v_t"))
            m.load_ptr(local, "v_t", link)
            m.call_unit(INSERT, [local, "v_v"], local, dst="v_a")
            m.add(f"assert (v_a != null) ==> (perm({LV('v_a')}) > none)")
            m.add(unfold_ins("v_t"))
            m.store_ptr("v_t", link, "v_a")
        return body

    m.ifelse(brk_cond(m, "v_t == null"), leaf)
    # if (v < t->value) { ... } else if (v > t->value) { ... }
    m.add(unfold_ins("v_t"))
    m.load_int("v_x", "v_t")

    def second():
        m.add(unfold_ins("v_t"))
        m.load_int("v_x", "v_t")
        m.ifelse(brk_cond(m, "v_v > v_x"), branch(1, "v_r"))
    m.ifelse(brk_cond(m, "v_v < v_x"), branch(0, "v_l"), second)
    ret_result(m, "v_t")
    finish(m, ["res"])
    return m


def tree_contains(name=CONTAINS):
    m = M(name, [("p_t", "Ref"), ("p_v", "Int")], [("res", "Int")],
          reqs=[rng("p_v"), wfs("p_t"), unit("p_t")],
          enss=[rng("res"), unit("p_t")], dec=f"{PRED}(p_t)",
          comment="C/C++ function `tree_contains` (the tree in and out; recursion on a local that took t->left)",
          structs="p_t=struct_0_tree")
    for n in ("v_t", "v_l", "v_r"):
        m.var(n)
    for n in ("v_v", "v_x", "v_in"):
        m.var(n, "Int")
    m.add("v_t := p_t", "v_v := p_v")

    def nul():
        m.add("res := 0")
        ret_param_unit(m, "p_t")
    m.ifelse(brk_cond(m, "v_t == null"), nul)
    m.add(unfold_ins("v_t"))
    m.load_int("v_x", "v_t")

    def found():
        m.add("res := 1")
        ret_param_unit(m, "p_t")
    m.ifelse(brk_cond(m, "v_v == v_x"), found)
    m.add(unfold_ins("v_t"))
    m.load_int("v_x", "v_t")

    def left():
        m.add(unfold_ins("v_t"))
        m.load_ptr("v_l", "v_t", 0)
        m.call_unit(CONTAINS, ["v_l", "v_v"], "v_l", dst="v_in")
        m.add(f"res := v_in")
        ret_param_unit(m, "p_t")
    m.ifelse(brk_cond(m, "v_v < v_x"), left)
    m.add(unfold_ins("v_t"))
    m.load_ptr("v_r", "v_t", 1)
    m.call_unit(CONTAINS, ["v_r", "v_v"], "v_r", dst="v_in")
    m.add("res := v_in")
    ret_param_unit(m, "p_t")
    finish(m, ["p_t"])
    return m


def tree_dispose(name=DISPOSE, extra_recursion=None, comment=None):
    m = M(name, [("p_t", "Ref")], [],
          reqs=[wfs("p_t"), unit("p_t")], enss=[], dec=f"{PRED}(p_t)",
          comment=comment or "C/C++ function `tree_dispose` (tree_dispose(t->left); tree_dispose(t->right); free(t);)",
          structs="p_t=struct_0_tree")
    for n in ("v_t", "v_l", "v_r"):
        m.var(n)
    m.add("v_t := p_t")

    def body():
        m.add(unfold_ins("v_t"))
        m.load_ptr("v_l", "v_t", 0)
        m.call_unit(name, ["v_l"], "v_l")
        m.add(unfold_ins("v_t"))
        m.load_ptr("v_r", "v_t", 1)
        m.call_unit(name, ["v_r"], "v_r")
        m.add(unfold_ins("v_t"))
        m.add(free_rows("v_t"))
        m.add("f_free__8(v_t)")
    m.ifelse("(((v_t != null) ? 1 : 0) != 0)", body)
    m.add("goto l_end")
    finish(m, [])
    return m


def tree_descend(name=DESCEND):
    m = M(name, [("p_t", "Ref")], [],
          reqs=[wfs("p_t"), unit("p_t")], enss=[], dec="",
          comment="C/C++ function `tree_descend` (a loop down the left side, disposing each right subtree by a call; `decreases PL(t)` implied by the invariant)",
          structs="p_t=struct_0_tree")
    for n in ("v_t", "v_l", "v_r"):
        m.var(n)
    m.add("v_t := p_t")
    m.add(fod("v_t", "loop entry"))

    def loop():
        m.add(f"assert (v_t != null) ==> (perm({LV('v_t')}) > none)")
        m.add("if (!(((v_t != null) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}")
        m.add(unfold_ins("v_t"))
        m.load_ptr("v_r", "v_t", 1)
        m.call_unit(DISPOSE, ["v_r"], "v_r")
        m.add(unfold_ins("v_t"))
        m.load_ptr("v_l", "v_t", 0)
        m.add(unfold_ins("v_t"))
        m.add(free_rows("v_t"))
        m.add("f_free__8(v_t)")
        m.copy_ptr("v_t", "v_l")
        m.add(fod("v_t", "back edge"))
        m.add(leak_rows(["v_t"]))
    m.sub(f"while (true)\n  invariant {wfs('v_t')}\n  invariant {unit('v_t')}\n  decreases {PRED}(v_t)\n{{", loop)
    m.add("label l_brk__1", "goto l_end")
    finish(m, [])
    return m


def main_fn():
    m = M(MAIN, [], [("res", "Int")], reqs=[], enss=[rng("res")], dec="",
          comment="C/C++ function `main` (root = insert(root, 5); insert(root, 3); insert(root, 8); contains; dispose)",
          structs="")
    m.var("v_root")
    m.var("v_found", "Int")
    m.add("v_root := null")
    for k in (5, 3, 8):
        t = m.tmp()
        m.call_unit(INSERT, ["v_root", str(k)], "v_root", dst=t)
        m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_root := {t}")
    t = m.tmp("Int")
    m.call_unit(CONTAINS, ["v_root", "3"], "v_root", dst=t)
    m.add(f"v_found := {t}")
    m.call_unit(DISPOSE, ["v_root"], "v_root")
    m.add("res := 0", "goto l_end")
    finish(m, [])
    return m


# ---- the twins

def twin_self():
    """a recursive call on t itself, after the unfold"""
    m = M("f_tree_self__6", [("p_t", "Ref")], [], reqs=[wfs("p_t"), unit("p_t")], enss=[], dec=f"{PRED}(p_t)",
          comment="twin: the recursive call is on t itself (not on a subtree): termination.failed at the call",
          structs="p_t=struct_0_tree")
    m.var("v_t")
    m.var("v_x", "Int")
    m.add("v_t := p_t")

    def body():
        m.add(unfold_ins("v_t"))
        m.load_int("v_x", "v_t")
        m.call_unit("f_tree_self__6", ["v_t"], "v_t", mark="CALL")
    m.ifelse("(((v_t != null) ? 1 : 0) != 0)", body)
    m.add("goto l_end")
    finish(m, [])
    return m


def twin_fresh():
    """a recursive call on a freshly allocated node, no unfold of t"""
    m = M("f_tree_fresh__6", [("p_t", "Ref")], [], reqs=[wfs("p_t"), unit("p_t")], enss=[], dec=f"{PRED}(p_t)",
          comment="twin: the recursive call is on a freshly allocated node (before any unfold): termination.failed at the call; t is disposed by tree_dispose (a method outside the recursion's component)",
          structs="p_t=struct_0_tree")
    m.var("v_t")
    m.var("v_n")
    m.add("v_t := p_t")
    m.malloc("v_n")
    m.store_ptr("v_n", 0, "null")
    m.store_ptr("v_n", 1, "null")
    m.store_int("v_n", "0")
    m.call_unit("f_tree_fresh__6", ["v_n"], "v_n", mark="CALL")
    m.call_unit(DISPOSE, ["v_t"], "v_t")
    m.add("goto l_end")
    finish(m, [])
    return m


def twin_unheld(distinct=False):
    """an unheld argument at a recursive call: q has no unit"""
    m = M("f_tree_unheld__6", [("p_t", "Ref"), ("p_q", "Ref")], [],
          reqs=[wfs("p_t"), wfs("p_q"), unit("p_t")] + (["p_q != null && p_q != p_t"] if distinct else []), enss=[], dec=f"{PRED}(p_t)",
          comment="twin: the recursive call is on q, a parameter whose tree the function does not hold: the held row of the call (permission) alone",
          structs="p_t=struct_0_tree p_q=struct_0_tree")
    m.var("v_t")
    m.var("v_q")
    m.add("v_t := p_t", "v_q := p_q")
    m.call_unit("f_tree_unheld__6", ["v_q", "v_q"], "v_q", marks={"tok": "ROW"}, mark="CALL")
    m.call_unit(DISPOSE, ["v_t"], "v_t")
    m.add("goto l_end")
    finish(m, [])
    return m


def twin_unheld_sub():
    """the subtree's unit was consumed by the first call; the second call on the same subtree is unheld"""
    m = M("f_tree_twice__6", [("p_t", "Ref")], [], reqs=[wfs("p_t"), unit("p_t")], enss=[], dec=f"{PRED}(p_t)",
          comment="twin: tree_dispose(t->left) twice: the second call is on a subtree the function no longer holds (permission rows of the call)",
          structs="p_t=struct_0_tree")
    for n in ("v_t", "v_l", "v_r"):
        m.var(n)
    m.add("v_t := p_t")

    def body():
        m.add(unfold_ins("v_t"))
        m.load_ptr("v_l", "v_t", 0)
        m.call_unit("f_tree_twice__6", ["v_l"], "v_l")
        m.call_unit("f_tree_twice__6", ["v_l"], "v_l", marks={"tok": "ROW"}, mark="CALL")
        m.add(unfold_ins("v_t"))
        m.load_ptr("v_r", "v_t", 1)
        m.call_unit(DISPOSE, ["v_r"], "v_r")
        m.add(unfold_ins("v_t"))
        m.add(free_rows("v_t"))
        m.add("f_free__8(v_t)")
    m.ifelse("(((v_t != null) ? 1 : 0) != 0)", body)
    m.add("goto l_end")
    finish(m, [])
    return m


def all_methods():
    return [tree_insert(), tree_contains(), tree_dispose(), tree_descend(), main_fn()]


def build():
    out = {}
    fx = Fixture("s59_r_recursion.vpr",
                 ["S59 (r) the recursion over a tree: tree_insert, tree_contains, tree_dispose as methods with `decreases PL(t)`, a loop that descends the left side and disposes each right subtree by a call (`decreases PL(t)`), main. The guarded inserted unfolds, the recursive calls on locals that took t->left / t->right (item 11), the folds on demand at the calls and the returns, the sibling row. Expected: verified, no import."])
    fx.add(trusted())
    for m in all_methods():
        fx.add(m.render() + [""])
    fx.write()
    out["r"] = fx

    for fname, desc, builder, expects in [
        ("s59_r_self_call_fail.vpr", ["S59 (r) twin: tree_self calls itself on t after the unfold (not on a subtree). Expected: termination:tuple.false at the call, no other error."], twin_self, [("CALL", "termination:tuple.false")]),
        ("s59_r_fresh_call_fail.vpr", ["S59 (r) twin: tree_fresh calls itself on a freshly allocated node before any unfold. Expected: termination:tuple.false at the call, no other error."], twin_fresh, [("CALL", "termination:tuple.false")]),
    ]:
        f = Fixture(fname, desc, expects)
        f.add(trusted())
        f.add(tree_dispose().render() + [""])
        f.add(builder().render() + [""])
        f.write()
    for fname, desc, builder, expects in [
        ("s59_r_unheld_fail.vpr", ["S59 (r) twin: the recursive call is on q, a parameter whose tree the function does not hold. Expected: the permission row of the call's fold on demand (the first block row that fails) alone, no termination error."], twin_unheld, [("ROW", "assert:assertion.false")]),
        ("s59_r_unheld2_fail.vpr", ["S59 (r) twin, corrected copy of s59_r_unheld_fail.vpr: the same, with `requires p_q != null && p_q != p_t` (so q is a non-null tree other than t, and the fold on demand over q cannot be skipped or pass). Expected: the tok row of the call's fold on demand alone."], lambda: twin_unheld(True), [("ROW", "assert:assertion.false")]),
        ("s59_r_twice_fail.vpr", ["S59 (r) twin: `l = t->left; f(l); f(l);` the second call is on a subtree the first call consumed. Expected: one permission row at the second call, alone."], twin_unheld_sub, [("ROW", "assert:assertion.false")]),
    ]:
        f = Fixture(fname, desc, expects)
        f.add(trusted())
        f.add(tree_dispose().render() + [""])
        f.add(builder().render() + [""])
        f.write()
    return out


if __name__ == "__main__":
    build()
