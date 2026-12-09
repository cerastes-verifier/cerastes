#!/usr/bin/env python3
"""S59 (m): program (F), a folder tree by mutual ownership (port.md).  Also the (c) rows of (m) (cmode)."""
from lib2 import *

uni = U(St("folder", 0, [Mem("items", "link", "item"), Mem("id", "int")]),
        St("item", 1, [Mem("next", "link", "item"), Mem("sub", "link", "folder"), Mem("size", "int")]))
FO, IT = uni["folder"], uni["item"]
PREDS = [FO, IT]
ALL = {"folder": FO, "item": IT}

NEW, ADD, WRAP, IDISP, FDISP, MAIN = "f_folder_new__1", "f_folder_add__2", "f_folder_wrap__3", "f_items_dispose__4", "f_folder_dispose__5", "f_main__6"


def finish(m, exempt):
    m.add("assert false", "label l_end", leak_rows(PREDS, exempt))


def ret_result(m, S, val):
    m.copy_ptr("res", val)
    m.add(f"assert {wfs('res', S)}")
    m.add(fod("res", S, "return"))
    m.add("assert res != null")
    m.add("goto l_end")


def folder_new(cm=False):
    m = M(uni, NEW, [], [("res", "Ref")], reqs=[], enss=[wfs("res", FO), unit("res", FO), "res != null"],
          comment="C/C++ function `folder_new`", structs=f"res={FO.tag}")
    m.cmode = cm
    m.var("v_f")
    m.mk("start")
    m.malloc("v_f", FO)
    m.store_ptr("v_f", FO, 0, "null")
    m.store_int("v_f", FO, 1, "0")
    m.mk("before_ret")
    ret_result(m, FO, "v_f")
    finish(m, {"folder": ["res"]})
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


def folder_add(cm=False, drop_unit_back=False):
    m = M(uni, ADD, [("p_f", "Ref"), ("p_size", "Int")], [],
          reqs=[rng("p_size")] + site_contract("p_f", FO), enss=site_contract("p_f", FO),
          comment="C/C++ function `folder_add` (a block site over the folder: the closure covers the one link leaf with the instance over f->items)",
          structs=f"p_f={FO.tag}")
    m.cmode = cm
    for n in ("v_f", "v_i", "v_h"):
        m.var(n)
    m.var("v_size", "Int")
    m.add("v_f := p_f", "v_size := p_size")
    m.mk("start", ["cv0"] and [cv("p_f", FO, 0)])
    m.malloc("v_i", IT)
    m.load_ptr("v_h", "v_f", FO, 0)
    m.store_ptr("v_i", IT, 0, "v_h")
    m.store_ptr("v_i", IT, 1, "null")
    m.store_int("v_i", IT, 2, "v_size")
    m.store_ptr("v_f", FO, 0, "v_i")
    m.mk("before_ret")
    m.add(site_hand_over("p_f", FO, "return"))
    exm(m, "p_f", FO)
    m.add("goto l_end")
    finish_site(m, "p_f", FO)
    return m


def finish_site(m, a, S):
    m.add("assert false", "label l_end", site_leaks_list(a, S))


def folder_wrap(cm=False, no_fold=False, drop_inner=False):
    m = M(uni, WRAP, [("p_inner", "Ref"), ("p_id", "Int")], [("res", "Ref")],
          reqs=[rng("p_id"), wfs("p_inner", FO), unit("p_inner", FO)],
          enss=[wfs("res", FO), unit("res", FO), "res != null"],
          comment="C/C++ function `folder_wrap` (two nodes open at the return: the inner one is folded by the written CERASTES_FOLD(cerastes_owns_block(i)))",
          structs=f"p_inner={FO.tag} res={FO.tag}")
    m.cmode = cm
    for n in ("v_inner", "v_f", "v_i"):
        m.var(n)
    m.var("v_id", "Int")
    m.add("v_inner := p_inner", "v_id := p_id")
    m.mk("start", ["p_inner"])
    m.malloc("v_f", FO)
    m.malloc("v_i", IT)
    m.store_ptr("v_i", IT, 0, "null")
    m.store_ptr("v_i", IT, 1, "v_inner")
    m.store_int("v_i", IT, 2, "0")
    m.store_ptr("v_f", FO, 0, "v_i")
    m.store_int("v_f", FO, 1, "v_id")
    if not no_fold:
        m.add(written_fold("v_i", IT, "CERASTES_FOLD(cerastes_owns_block(i))"))
    m.mk("before_ret")
    ret_result(m, FO, "v_f")
    finish(m, {"folder": ["res"]})
    return m


def items_dispose(name=IDISP, bug=None, cm=False):
    m = M(uni, name, [("p_i", "Ref")], [], reqs=[wfs("p_i", IT), unit("p_i", IT)], enss=[], dec=f"{IT.pred}(p_i)",
          comment="C/C++ function `items_dispose` (folder_dispose(i->sub); items_dispose(i->next); free(i); the measure PL_item(i), implied)",
          structs=f"p_i={IT.tag}")
    m.cmode = cm
    for n in ("v_i", "v_s", "v_n", "v_fr"):
        m.var(n)
    m.add("v_i := p_i")
    m.mk("start", ["p_i"])

    def body():
        m.add(unfold_ins("v_i", IT))
        m.mk("after_unfold")
        if bug == "self":
            m.call_unit(name, ["v_i"], "v_i", IT, mark="CALL")
            return
        m.load_ptr("v_s", "v_i", IT, 1)
        if bug == "fresh":
            m.add(f"v_fr := {NEW}()")
            m.add(f"assert (v_fr != null) ==> (perm({LV('v_fr')}) > none)")
            m.call_unit(FDISP, ["v_fr"], "v_fr", FO, mark="CALL")
        m.call_unit(FDISP, ["v_s"], "v_s", FO, mark="CALL_F")
        m.mk("after_call_f", [])
        m.add(unfold_ins("v_i", IT))
        m.load_ptr("v_n", "v_i", IT, 0)
        if bug != "leak":
            m.call_unit(name, ["v_n"], "v_n", IT)
        m.mk("after_call_i")
        m.add(unfold_ins("v_i", IT))
        m.free("v_i", IT)
    m.ifelse("(((v_i != null) ? 1 : 0) != 0)", body)
    m.add("goto l_end")
    if bug == "leak":
        m.add("assert false", "label l_end", leak_rows(PREDS, {}))
        # mark the PL_item row
        m.b[-1] = m.b[-1] + " //@LEAK"
        m.b[-2], m.b[-1] = m.b[-2], m.b[-1]
    else:
        finish(m, {})
    return m


def folder_dispose(name=FDISP, bug=None, cm=False):
    m = M(uni, name, [("p_f", "Ref")], [], reqs=[wfs("p_f", FO), unit("p_f", FO)], enss=[], dec=f"{FO.pred}(p_f)",
          comment="C/C++ function `folder_dispose` (items_dispose(f->items); free(f); the measure PL_folder(f), implied)",
          structs=f"p_f={FO.tag}")
    m.cmode = cm
    for n in ("v_f", "v_it"):
        m.var(n)
    m.add("v_f := p_f")
    m.mk("start", ["p_f"])

    def body():
        m.add(unfold_ins("v_f", FO))
        m.mk("after_unfold")
        if bug == "self":
            m.call_unit(name, ["v_f"], "v_f", FO, mark="CALL")
            return
        m.load_ptr("v_it", "v_f", FO, 0)
        m.call_unit(IDISP, ["v_it"], "v_it", IT)
        m.mk("after_call")
        m.add(unfold_ins("v_f", FO))
        m.free("v_f", FO)
    m.ifelse("(((v_f != null) ? 1 : 0) != 0)", body)
    m.add("goto l_end")
    finish(m, {})
    return m


def main_fn(cm=False):
    m = M(uni, MAIN, [], [("res", "Int")], reqs=[], enss=[rng("res")],
          comment="C/C++ function `main` (a = folder_new(1); b = folder_wrap(a, 2); folder_add(b, 10); folder_dispose(b))",
          structs="")
    m.cmode = cm
    m.var("v_a")
    m.var("v_b")
    t = m.tmp()
    m.add(f"{t} := {NEW}()", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", "v_a := " + t)
    m.mk("after_new", [("v_a",)])
    t = m.tmp()
    m.call_unit(WRAP, ["v_a", "2"], "v_a", FO, dst=t)
    m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", "v_b := " + t)
    m.mk("after_wrap", [("v_b",)])
    m.add(unfold_ins("v_b", FO))
    m.add(site_hand_over("v_b", FO, "call"))
    m.add(f"assert (v_b != null) ==> (perm({LV('v_b')}) > none)")
    m.add(f"{ADD}(v_b, 10)")
    m.mk("after_add", [cv("v_b", FO, 0)])
    m.call_unit(FDISP, ["v_b"], "v_b", FO)
    m.mk("end")
    m.add("res := 0", "goto l_end")
    finish(m, {})
    return m


def methods(cm=False):
    return [folder_new(cm), folder_add(cm), folder_wrap(cm), items_dispose(cm=cm), folder_dispose(cm=cm), main_fn(cm)]


def mk_fixture(fname, desc, expects, ms, only_needed=True):
    f = Fixture(uni, fname, desc, expects)
    f.add(trusted(uni, ["folder", "item"]))
    for m in ms:
        f.add(m.render())
    f.write()


def build():
    mk_fixture("s59_m_folders.vpr",
               ["S59 (m) program (F): a folder tree by mutual ownership. PL_folder and PL_item nest each other; folder_new, folder_add (block site), folder_wrap (written fold), items_dispose and folder_dispose (instance measures in one recursion cycle, implied), main. Expected: verified, no import."],
               [], methods())
    base = [folder_new(), folder_add(), folder_wrap(), items_dispose(), folder_dispose(), main_fn()]
    # the twins replace the one function (the others are as above)
    def swap(repl):
        out = []
        for m in base:
            for r in repl:
                if r.name == m.name or (r.name.startswith(m.name.split("__")[0]) and False):
                    m = r
            out.append(m)
        return out

    def twin(fname, desc, expects, mm):
        ms = [x if x.name != mm.name else mm for x in base]
        mk_fixture(fname, desc, expects, ms)

    twin("s59_m_self_items_fail.vpr",
         ["S59 (m) twin: items_dispose calls itself on the instance it unfolded (after the unfold and the fold on demand), then disposes the rest. Expected: termination:tuple.false at that call alone."],
         [("CALL", "termination:tuple.false")], items_dispose(bug="self"))
    twin("s59_m_self_folder_fail.vpr",
         ["S59 (m) twin: folder_dispose calls itself on the instance it unfolded. Expected: termination:tuple.false at that call alone."],
         [("CALL", "termination:tuple.false")], folder_dispose(bug="self"))
    twin("s59_m_fresh_fail.vpr",
         ["S59 (m) twin: items_dispose calls folder_dispose on a freshly created folder (folder_new()), a call into the mutual cycle that is not on a smaller instance of PL_item(i); the rest as in the verifying fixture. Expected: termination:tuple.false at that call alone."],
         [("CALL", "termination:tuple.false")], items_dispose(bug="fresh"))
    twin("s59_m_leak_fail.vpr",
         ["S59 (m) twin: items_dispose does not dispose the rest (no items_dispose(i->next)). Expected: the leak row of the PL_item instance at the method's end alone."],
         [("LEAK", "assert:assertion.false")], items_dispose(bug="leak"))
    # wrap without its written fold
    ms = [x if x.name != WRAP else folder_wrap(no_fold=True) for x in base]
    f = Fixture(uni, "s59_m_wrap_nofold_fail.vpr",
                ["S59 (m) twin: folder_wrap without the written fold of i: the fold on demand at the return is one node deep, so the held row of f's link (PL_item(i)) fails. Expected: the held row at the return (the fold on demand over res) alone."],
                [("HELD", "assert:assertion.false")])
    fs = [m for m in ms]
    f.add(trusted(uni, ["folder", "item"]))
    for m in fs:
        if m.name == WRAP:
            # mark the held row of the link in the return's fold on demand
            txt = "\n".join(m.render())
            txt = txt.replace(f"assert (res != null) ==> (perm({IT.pred}({cv('res', FO, 0)})) >= write)",
                              f"assert (res != null) ==> (perm({IT.pred}({cv('res', FO, 0)})) >= write) //@HELD")
            f.add(txt + "\n")
        else:
            f.add(m.render())
    f.write()

    # (c) feasibility
    ms = methods(cm=True)
    f = Fixture(uni, "s59_c_m_feasible_fail.vpr",
                ["S59 (c) feasibility rows of (m): `assert false` markers, each in a branch on a fresh Bool, after every contract (each method's requires; after each call: the callee's ensures; before the returns), each link null and not. Expected: every marker fails."],
                "ALL")
    f.add(trusted(uni, ["folder", "item"]))
    for m in ms:
        f.add(m.render())
    f.write()


if __name__ == "__main__":
    build()
