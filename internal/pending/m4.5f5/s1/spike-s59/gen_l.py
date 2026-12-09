#!/usr/bin/env python3
"""S59 (l): item 13's loop place of a link leaf (an ordinary loop that loads s->head of a requires site) and item 14's
hand-over of a holder / a node variable by its block site inside a loop."""
from lib2 import *

uni = U(St("node", 0, [Mem("next", "link", "node"), Mem("value", "int")]),
        St("stack", 1, [Mem("head", "link", "node")]))
ND, ST = uni["node"], uni["stack"]
PREDS = [ND]
MIN, MAX = "(-2147483648)", "2147483647"


def ovf(e):
    return f"assert !((({e}) < {MIN}) || ({MAX} < ({e})))"


def finish(m, exempt):
    m.add("assert false", "label l_end", leak_rows(PREDS, exempt))


def loop_head(v, S, mark=None):
    return f"while (true)\n  invariant {wfs(v, S)}\n  invariant {unit(v, S)}\n  decreases {S.pred}({v})" + (f" //@{mark}" if mark else "") + "\n{"


def nodes_dispose(name="f_nodes_dispose__1", cm=False):
    m = M(uni, name, [("p_n", "Ref")], [], reqs=[wfs("p_n", ND), unit("p_n", ND)], enss=[],
          comment="C/C++ function `nodes_dispose` (a predicate loop over the list)", structs=f"p_n={ND.tag}")
    m.cmode = cm
    for n in ("v_n", "v_next"):
        m.var(n)
    m.add("v_n := p_n")
    m.add(fod("v_n", ND, "loop entry"))

    def loop():
        m.add(f"assert (v_n != null) ==> (perm({LV('v_n')}) > none)")
        m.add("if (!(((v_n != null) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}")
        m.add(unfold_ins("v_n", ND))
        m.load_ptr("v_next", "v_n", ND, 0)
        m.add(unfold_ins("v_n", ND))
        m.free("v_n", ND)
        m.copy_ptr("v_n", "v_next")
        m.add(fod("v_n", ND, "back edge"))
        m.add(leak_rows(PREDS, {"node": ["v_n"]}))
    m.sub(loop_head("v_n", ND), loop)
    m.add("label l_brk__1", "goto l_end")
    finish(m, {})
    return m


def exm(m, a, S):
    for i, k in enumerate(S.links()):
        m.var(f"exm_L{i}")
        m.add(f"exm_L{i} := (perm({cv(a, S, k)}) > none) ? {cv(a, S, k)} : null")


def site_leaks_list(a, S):
    ex = {}
    for i, k in enumerate(S.links()):
        ex.setdefault(S.mems[k].tgt.name, []).append(f"exm_L{i}")
    L = [f"assert forperm t: Ref [t.tok] :: (offset_of({a}) == 0) && (t == loc(block_of({a}), (-1)))"]
    for P in PREDS:
        e = " || ".join(f"(x == {x})" for x in ex.get(P.name, [])) or "false"
        L.append(f"assert forperm x: Ref [{P.pred}(x)] :: (x == null) || {e}")
    return L


def stack_dispose(name="f_stack_dispose__2", cm=False):
    m = M(uni, name, [("p_s", "Ref")], [], reqs=site_contract("p_s", ST), enss=[],
          comment="C/C++ function `stack_dispose` (a block site over the stack; n = s->head at function level, a predicate loop frees the nodes, free(s))",
          structs=f"p_s={ST.tag}")
    m.cmode = cm
    for n in ("v_s", "v_n", "v_next"):
        m.var(n)
    m.add("v_s := p_s")
    m.mk("start", [cv("p_s", ST, 0)])
    m.load_ptr("v_n", "v_s", ST, 0)
    m.add(fod("v_n", ND, "loop entry"))

    def loop():
        m.add(f"assert (v_n != null) ==> (perm({LV('v_n')}) > none)")
        m.add("if (!(((v_n != null) ? 1 : 0) != 0)) {", "  goto l_brk__2", "}")
        m.add(unfold_ins("v_n", ND))
        m.load_ptr("v_next", "v_n", ND, 0)
        m.add(unfold_ins("v_n", ND))
        m.free("v_n", ND)
        m.copy_ptr("v_n", "v_next")
        m.add(fod("v_n", ND, "back edge"))
        m.add(leak_rows(PREDS, {"node": ["v_n"]}))
    m.sub(loop_head("v_n", ND), loop)
    m.add("label l_brk__2")
    m.mk("after_loop", [("v_n", "nn")])
    m.free("v_s", ST)
    m.add("goto l_end")
    finish(m, {})
    return m


def g_loop(cm=False, dispose=True, call_name="f_stack_dispose__2"):
    """item 14: a loop that creates, fills and disposes a holder per iteration"""
    m = M(uni, "f_g__3", [("p_k", "Int")], [], reqs=[rng("p_k"), "(0 <= p_k) && (p_k <= 3)"], enss=[],
          comment="C/C++ function `g` (a loop whose body declares the holder s, allocates it, fills s->head = NULL, and hands it to stack_dispose by its block site: item 14's fold on demand over the loaded leaf stands inside the loop, so the loop is a predicate loop; the invariant holds integers only)",
          structs="")
    m.cmode = cm
    m.var("v_s")
    m.var("v_k", "Int")
    m.var("v_i", "Int")
    m.add("v_k := p_k", "v_i := 0")
    m.mk("start")

    def body():
        m.mk("body_start")
        m.malloc("v_s", ST)
        m.store_ptr("v_s", ST, 0, "null")
        m.mk("filled")
        if dispose:
            m.add(site_hand_over("v_s", ST, "call"))
            m.add(f"assert (v_s != null) ==> (perm({LV('v_s')}) > none)")
            m.add(f"{call_name}(v_s)")
        m.add(ovf("v_i + 1"), "v_i := v_i + 1")
        lr = leak_rows(PREDS, {})
        lr[0] += " //@NOTDISP" if not dispose else ""
        m.add(lr)
    m.sub(f"while (v_i < v_k)\n  invariant {rng('v_i')}\n  invariant {rng('v_k')}\n  invariant (0 <= v_i) && (v_i <= v_k)\n  decreases v_k - v_i\n{{", body)
    m.mk("after_loop")
    m.add("goto l_end")
    finish(m, {})
    return m


def node_free(cm=False):
    m = M(uni, "f_node_free__4", [("p_n", "Ref")], [], reqs=site_contract("p_n", ND), enss=[],
          comment="C/C++ function `node_free` (requires(cerastes_owns_block(n)): a block site over a list node; the tail it covers goes to nodes_dispose, then free(n))",
          structs=f"p_n={ND.tag}")
    m.cmode = cm
    for n in ("v_n", "v_next"):
        m.var(n)
    m.add("v_n := p_n")
    m.mk("start", [cv("p_n", ND, 0)])
    m.load_ptr("v_next", "v_n", ND, 0)
    m.call_unit("f_nodes_dispose__1", ["v_next"], "v_next", ND)
    m.free("v_n", ND)
    m.add("goto l_end")
    finish(m, {})
    return m


def detach_all(cm=False, detach=True, call=True, free_n=False, rows_only=False, force_second=True, mark_dec=False):
    m = M(uni, "f_detach_all__5", [("p_n", "Ref")], [], reqs=[wfs("p_n", ND), unit("p_n", ND)], enss=[],
          comment="C/C++ function `detach_all` (a predicate loop over the list: next = n->next; n->next = NULL; node_free(n); n = next; the loop holds n and hands it to node_free by its block site: item 14)" if detach else
          "C/C++ function `detach_all_bad` (the same without n->next = NULL: the call's site closure takes the tail, then the back edge asks for it again)",
          structs=f"p_n={ND.tag}")
    m.cmode = cm
    for n in ("v_n", "v_next"):
        m.var(n)
    m.add("v_n := p_n")
    m.add(fod("v_n", ND, "loop entry"))

    def loop():
        m.add(f"assert (v_n != null) ==> (perm({LV('v_n')}) > none)")
        m.add("if (!(((v_n != null) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}")
        m.add(unfold_ins("v_n", ND))
        m.mk("body_start", [("v_n",)])
        m.load_ptr("v_next", "v_n", ND, 0)
        if detach:
            m.add(unfold_ins("v_n", ND))
            m.store_ptr("v_n", ND, 0, "null")
        m.add(unfold_ins("v_n", ND))
        if rows_only:
            m.add(site_hand_over("v_n", ND, "call"))
            m.free("v_n", ND) if False else None
        if call:
            m.add(site_hand_over("v_n", ND, "call", force_second=force_second))
            m.add(f"assert (v_n != null) ==> (perm({LV('v_n')}) > none)")
            m.add("f_node_free__4(v_n)")
        elif free_n:
            m.free("v_n", ND)
        m.mk("after_call", ["v_next"])
        if detach:
            m.copy_ptr("v_n", "v_next")
        else:
            m.add("assert (v_next != null) ==> (perm(lvloc(block_of(v_next)).lv) > none) //@ROW", "v_n := v_next")
        m.add(fod("v_n", ND, "back edge"))
        m.add(leak_rows(PREDS, {"node": ["v_n"]}))
    m.sub(loop_head("v_n", ND, "LOOPDEC" if mark_dec else None), loop)
    m.add("label l_brk__1")
    m.mk("after_loop", [("v_n", "nn")])
    m.add("goto l_end")
    finish(m, {})
    return m


# ---- item 13

def count_empty(variant="ok", cm=False):
    name = "f_stack_count_empty__6"
    m = M(uni, name, [("p_s", "Ref"), ("p_k", "Int")], [("res", "Int")],
          reqs=[rng("p_k")] + site_contract("p_s", ST) + ["(0 <= p_k) && (p_k <= 100)"],
          enss=[rng("res")] + site_contract("p_s", ST) + ["(0 <= res) && (res <= p_k)"],
          comment=f"C/C++ function `stack_count_empty` (variant {variant}: an ordinary loop; item 13's liveness-only place `eb` for the leaf s->head)",
          structs=f"p_s={ST.tag}")
    m.cmode = cm
    S = "v_s"
    c = cell(S, 0)
    for n in ("v_s", "eb", "vs_s", "v_h", "v_n"):
        m.var(n)
    for n in ("v_k", "v_i", "v_total"):
        m.var(n, "Int")
    for n in ("kl_s", "kt_s", "kv_s", "kd_s", "kl_eb"):
        m.var(n, "Perm")
    m.var("ds_s", "Bool")
    m.add("v_s := p_s", "v_k := p_k", "v_i := 0", "v_total := 0")
    m.mk("start", [cv("p_s", ST, 0)])
    if variant in ("local_copy_only", "alias_ok"):
        m.load_ptr("v_n", "v_s", ST, 0)
    # the entry snapshots (record 0071 item 11/12 as the baseline emits them) and item 13's place
    m.add(f"kl_s := perm({LV(S)})", "if (kl_s > none) { }",
          f"kt_s := perm({TOK(S)})", "if (kt_s > none) { }",
          f"kv_s := perm({cv(S, ST, 0)})", "if (kv_s > none) { }",
          f"kd_s := perm({cd(S, ST, 0)})", "if (kd_s > none) { }",
          "ds_s := false", f"if (kd_s > none) {{", f"  ds_s := {cd(S, ST, 0)}", "}",
          f"if (kv_s > none) {{", f"  vs_s := {cv(S, ST, 0)}", "}")
    use_eb = variant != "local_copy_only"
    if use_eb:
        m.add("eb := null", "if (kv_s > none) {", f"  eb := {cv(S, ST, 0)}", "}",
              "assert (eb != null) ==> (lvloc(block_of(eb)) != lvloc(block_of(v_s)))",
              f"kl_eb := perm(lvloc(block_of(eb)).lv)", "if (kl_eb > none) { }")
    inv = []
    if variant != "local_copy_only":
        inv += [f"({S} != null) ==> (acc({cv(S, ST, 0)}, kv_s) && acc({cd(S, ST, 0)}, kd_s))",
                f"({S} != null) ==> acc({LV(S)}, kl_s)",
                f"({S} != null) ==> acc({TOK(S)}, kt_s)",
                f"(({S} != null) && (kt_s > none)) ==> {TOK(S)}",
                f"(({S} != null) && (kv_s > none)) ==> ({cv(S, ST, 0)} == vs_s)",
                f"(({S} != null) && (((kv_s > none) && (kd_s > none)) && {cd(S, ST, 0)})) ==> {cellwf(S, ST, 0)}",
                f"(({S} != null) && ((kd_s > none) && ds_s)) ==> {cd(S, ST, 0)}"]
        inv += [f"((eb != null) && (({S} != null) ==> (lvloc(block_of(eb)) != lvloc(block_of({S}))))) ==> acc(lvloc(block_of(eb)).lv, kl_eb)"]
    inv = [rng("v_i"), rng("v_total")] + inv + ["(((0 <= v_i) && (v_i <= v_k)) && (0 <= v_total)) && (v_total <= v_i)",
           "((((0 <= v_i) && (v_i <= v_k)) && (0 <= v_total)) && (v_total <= v_i)) ==> (!(((v_k - v_i) < (-2147483648)) || (2147483647 < (v_k - v_i))))"]
    head = "while (v_i < v_k)\n" + "".join(f"  invariant {i}\n" for i in inv) + "  decreases v_k - v_i\n{"

    def body():
        if variant == "local_copy_only":
            m.add(f"assert (v_n != null) ==> (perm({LV('v_n')}) > none)", "if (v_n == null) {", "  assert true", "}")
            m.b[-4] = m.b[-4] + " //@USE"
            m.add(ovf("v_total + 1"), "v_total := v_total + 1") if False else None
        else:
            m.load_ptr("v_h", "v_s", ST, 0)
            if variant == "free_head":
                m.free("v_h", ND, mark="FREE")
            elif variant == "alias_ok":
                m.add(f"assert (v_n != null) ==> (perm({LV('v_n')}) > none)")
                m.add("if (v_h == v_n) {", "  " + ovf("v_total + 1"), "  v_total := v_total + 1", "}")
            else:
                m.add("if (((v_h == null) ? 1 : 0) != 0) {", "  " + ovf("v_total + 1"), "  v_total := v_total + 1", "}")
        m.add(ovf("v_i + 1"), "v_i := v_i + 1")
        if variant != "local_copy_only":
            c0 = cv(S, ST, 0)
            m.add(f"if (!(({S} != null) ==> (!((perm({c0}) < kv_s) || (perm({cd(S, ST, 0)}) < kd_s))))) {{", "  assert false", "}",
                  f"if (!(({S} != null) ==> (!(perm({LV(S)}) < kl_s)))) {{", "  assert false", "}",
                  f"if (!(({S} != null) ==> (!(perm({TOK(S)}) < kt_s)))) {{", "  assert false", "}",
                  f"assert (({S} != null) && ((kd_s > none) && ds_s)) ==> {cd(S, ST, 0)}",
                  f"assert (({S} != null) && (kv_s > none)) ==> ({c0} == vs_s)",
                  f"assert (({S} != null) && (((kv_s > none) && (kd_s > none)) && {cd(S, ST, 0)})) ==> {cellwf(S, ST, 0)}")
            m.add(f"assert ((eb != null) && (({S} != null) ==> (lvloc(block_of(eb)) != lvloc(block_of({S}))))) ==> (!(perm(lvloc(block_of(eb)).lv) < kl_eb)) //@NOTLOST")
            # strip the marker where it is not the point
    m.sub(head, body)
    m.mk("after_loop")
    m.add("res := v_total")
    m.add(site_hand_over("p_s", ST, "return"))
    exm(m, "p_s", ST)
    m.add("assert (0 <= res) && (res <= p_k)", "goto l_end", "assert false", "label l_end", site_leaks_list("p_s", ST))
    return m


def mk(fname, desc, expects, ms, names=("node", "stack")):
    f = Fixture(uni, fname, desc, expects, preds=[ND])
    f.add(trusted(uni, list(names)))
    for m in ms:
        f.add(m.render())
    f.write()


def build():
    # item 13
    for variant, fname, desc, exp in [
        ("ok", "s59_l_item13_loop.vpr", ["S59 (l) item 13: an ordinary loop that loads s->head of a requires block site over a stack holder (`if (s->head == NULL) total++`): a liveness-only place `eb` for the leaf (at the entry eb := the leaf, guarded as the value snapshot is; kl_eb := perm of its block's liveness cell; the invariant `eb != null ==> acc(lv(block_of(eb)), kl_eb)` under the alias guard against the holder's own liveness cell; the not-lost row at the back edge; no token, no cell, no instance: the instance stays in the frame). Expected: verified."], []),
        ("free_head", "s59_l_item13_free_head_fail.vpr", ["S59 (l) item 13 twin: the loop frees the head (`free(s->head)`): the place holds the liveness cell only, so the token and the cells that free asks for are not held. Expected: the first block row of free's call (the token row) fails; every failing row is at that one call."], [("FREE", "assert:assertion.false")]),
        ("local_copy_only", "s59_l_item13_local_copy_fail.vpr", ["S59 (l) item 13 twin: a local copy n = s->head taken before the loop and only used in it (the loop does not load the leaf: no place for it). Expected: the liveness use of n at the loop's first use fails (lifetime)."], [("USE", "assert:assertion.false")]),
        ("alias_ok", "s59_l_item13_alias_local.vpr", ["S59 (l) item 13: the loop loads s->head and also uses the local copy n = s->head taken before it (n and eb are one reference; n gets no place of its own). Expected: verified."], []),
    ]:
        m = count_empty(variant)
        txt_marked = m
        f = Fixture(uni, fname, desc, exp, preds=[ND])
        f.add(trusted(uni, ["node", "stack"]))
        t = "\n".join(m.render())
        # the NOTLOST marker is informational only; remove it where it is not expected
        t = t.replace(" //@NOTLOST", "")
        f.add(t + "\n")
        f.write()
    # (c) item 13
    f = Fixture(uni, "s59_c_l13_feasible_fail.vpr", ["S59 (c) feasibility of item 13's loop: `assert false` markers (each in a branch on a fresh Bool) at the requires, in the loop body and after the loop. Expected: every marker fails."], "ALL", preds=[ND])
    f.add(trusted(uni, ["node", "stack"]))
    m = count_empty("ok", cm=True)
    # markers inside the loop body
    t = "\n".join(m.render()).replace(" //@NOTLOST", "")
    f.add(t + "\n")
    f.write()
    # item 14
    mk("s59_l_item14_holder_loop.vpr",
       ["S59 (l) item 14: a loop that creates, fills (s->head = NULL) and disposes a holder per iteration: the call stack_dispose(s) hands the body's own holder over by its block site inside the loop (the fold on demand over the loaded leaf, null here, stands in the loop body; the loop is a predicate loop with an integer invariant). Includes stack_dispose and nodes_dispose. Expected: verified."],
       [], [nodes_dispose(), stack_dispose(), g_loop()])
    mk("s59_l_item14_not_disposed_fail.vpr",
       ["S59 (l) item 14 twin: the loop creates and fills the holder and does not dispose it. Expected: the back edge's token row (`forperm t [t.tok] :: false`) alone."],
       [("NOTDISP", "assert:assertion.false")], [nodes_dispose(), stack_dispose(), g_loop(dispose=False)])
    mk("s59_l_item14_node_site_loop.vpr",
       ["S59 (l) item 14: a node variable the loop holds handed to a callee by its block site inside the predicate loop over the list (node_free(n) requires(cerastes_owns_block(n)); the loop detaches the tail first: next = n->next; n->next = NULL; node_free(n); n = next). The call's fold on demand over the loaded leaf n->next (null) makes its own empty instance first, unconditionally (item 6's form: `if (a == null) { fold acc(PL(null), write) }`). Expected: verified."],
       [], [nodes_dispose(), node_free(), detach_all()])
    mk("s59_l_item14_node_site_loop_nonullfold_fail.vpr",
       ["S59 (l) item 14 contrast: the same without the call's own empty instance (the fold on demand over the leaf n->next folds PL(null) only when `perm(PL(null)) < write`, as a first-instance fold does). When the next node is null the call consumes the loop's own PL(null) and the back edge's fold makes a new one: Expected: Silicon's `termination` error at the loop's decreases clause (`Loop might not terminate`), nothing else."],
       [("LOOPDEC", "termination:tuple.false")], [nodes_dispose(), node_free(), detach_all(force_second=False, mark_dec=True)])
    mk("s59_l_item14_node_site_loop_fail.vpr",
       ["S59 (l) item 14 twin: the same as the verifying loop without n->next = NULL: node_free's site closure takes the tail (the instance over n->next), and the back edge's fold on demand over n = next then finds it gone. Expected: the liveness use of `next` in `n = next` (the callee freed the tail's block with the instance node_free took), alone."],
       [("ROW", "assert:assertion.false")], [nodes_dispose(), node_free(), detach_all(detach=False)])
    f = Fixture(uni, "s59_c_l14_feasible_fail.vpr", ["S59 (c) feasibility rows of item 14's loops: `assert false` markers (each in a branch on a fresh Bool) in g's loop, stack_dispose, node_free and detach_all. Expected: every marker fails."], "ALL", preds=[ND])
    f.add(trusted(uni, ["node", "stack"]))
    for m in [nodes_dispose(), stack_dispose(cm=True), g_loop(cm=True), node_free(cm=True), detach_all(cm=True)]:
        f.add(m.render())
    f.write()


if __name__ == "__main__":
    build()
