#!/usr/bin/env python3
"""S59 (n): a link into another cycle: (E)'s shelf over a plain entry list (entries without payload here)."""
from lib2 import *

uni = U(St("entry", 0, [Mem("next", "link", "entry"), Mem("key", "int")]),
        St("shelf", 1, [Mem("next", "link", "shelf"), Mem("entries", "link", "entry")]))
EN, SH = uni["entry"], uni["shelf"]
PREDS = [EN, SH]
PUSH, EDISP, SPUSH, SDISP, MAIN = "f_entry_push__1", "f_entries_dispose__2", "f_shelf_push__3", "f_shelves_dispose__4", "f_main__5"


def finish(m, exempt):
    m.add("assert false", "label l_end", leak_rows(PREDS, exempt))


def ret_result(m, S, val):
    m.copy_ptr("res", val)
    m.add(f"assert {wfs('res', S)}")
    m.add(fod("res", S, "return"))
    m.add("assert res != null")
    m.add("goto l_end")


def loop_head(v, S):
    return f"while (true)\n  invariant {wfs(v, S)}\n  invariant {unit(v, S)}\n  decreases {S.pred}({v})\n{{"


def entry_push(cm=False):
    m = M(uni, PUSH, [("p_rest", "Ref"), ("p_key", "Int")], [("res", "Ref")],
          reqs=[rng("p_key"), wfs("p_rest", EN), unit("p_rest", EN)], enss=[wfs("res", EN), unit("res", EN), "res != null"],
          comment="C/C++ function `entry_push`", structs=f"p_rest={EN.tag} res={EN.tag}")
    m.cmode = cm
    for n in ("v_rest", "v_e"):
        m.var(n)
    m.var("v_key", "Int")
    m.add("v_rest := p_rest", "v_key := p_key")
    m.mk("start", ["p_rest"])
    m.malloc("v_e", EN)
    m.store_ptr("v_e", EN, 0, "v_rest")
    m.store_int("v_e", EN, 1, "v_key")
    m.mk("before_ret")
    ret_result(m, EN, "v_e")
    finish(m, {"entry": ["res"]})
    return m


def entries_dispose(cm=False):
    m = M(uni, EDISP, [("p_e", "Ref")], [], reqs=[wfs("p_e", EN), unit("p_e", EN)], enss=[],
          comment="C/C++ function `entries_dispose` (a predicate loop: CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e)); the measure PL_entry(e), implied)",
          structs=f"p_e={EN.tag}")
    m.cmode = cm
    for n in ("v_e", "v_next"):
        m.var(n)
    m.add("v_e := p_e")
    m.add(fod("v_e", EN, "loop entry"))

    def loop():
        m.add(f"assert (v_e != null) ==> (perm({LV('v_e')}) > none)")
        m.add("if (!(((v_e != null) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}")
        m.add(unfold_ins("v_e", EN))
        m.mk("body_start", [("v_e",)])
        m.load_ptr("v_next", "v_e", EN, 0)
        m.add(unfold_ins("v_e", EN))
        m.free("v_e", EN)
        m.copy_ptr("v_e", "v_next")
        m.add(fod("v_e", EN, "back edge"))
        m.add(leak_rows(PREDS, {"entry": ["v_e"]}))
    m.sub(loop_head("v_e", EN), loop)
    m.add("label l_brk__1")
    m.mk("after_loop", [("v_e", "nn")])
    m.add("goto l_end")
    finish(m, {})
    return m


def shelf_push(cm=False):
    m = M(uni, SPUSH, [("p_rest", "Ref"), ("p_entries", "Ref")], [("res", "Ref")],
          reqs=[wfs("p_rest", SH), unit("p_rest", SH), wfs("p_entries", EN), unit("p_entries", EN)],
          enss=[wfs("res", SH), unit("res", SH), "res != null"],
          comment="C/C++ function `shelf_push` (two instances of two node predicates in one requires)",
          structs=f"p_rest={SH.tag} p_entries={EN.tag} res={SH.tag}")
    m.cmode = cm
    for n in ("v_rest", "v_entries", "v_s"):
        m.var(n)
    m.add("v_rest := p_rest", "v_entries := p_entries")
    m.mk("start", ["p_rest", "p_entries"])
    m.malloc("v_s", SH)
    m.store_ptr("v_s", SH, 0, "v_rest")
    m.store_ptr("v_s", SH, 1, "v_entries")
    m.mk("before_ret")
    ret_result(m, SH, "v_s")
    finish(m, {"shelf": ["res"]})
    return m


def shelves_dispose(cm=False, hand_entries=True, mark_leak=False):
    m = M(uni, SDISP, [("p_s", "Ref")], [], reqs=[wfs("p_s", SH), unit("p_s", SH)], enss=[],
          comment="C/C++ function `shelves_dispose` (a predicate loop; each shelf's entries, a variable the body declares, go to entries_dispose; the call trigger makes it a predicate loop)",
          structs=f"p_s={SH.tag}")
    m.cmode = cm
    for n in ("v_s", "v_next", "v_ent"):
        m.var(n)
    m.add("v_s := p_s")
    m.add(fod("v_s", SH, "loop entry"))

    def loop():
        m.add(f"assert (v_s != null) ==> (perm({LV('v_s')}) > none)")
        m.add("if (!(((v_s != null) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}")
        m.add(unfold_ins("v_s", SH))
        m.mk("body_start", [("v_s",)])
        m.load_ptr("v_next", "v_s", SH, 0)
        m.add(unfold_ins("v_s", SH))
        m.load_ptr("v_ent", "v_s", SH, 1)
        if hand_entries:
            m.call_unit(EDISP, ["v_ent"], "v_ent", EN)
        m.mk("after_call", ["v_ent"])
        m.add(unfold_ins("v_s", SH))
        m.free("v_s", SH)
        m.copy_ptr("v_s", "v_next")
        m.add(fod("v_s", SH, "back edge"))
        lr = leak_rows(PREDS, {"shelf": ["v_s"]})
        if mark_leak:
            lr[1] += " //@LEAK"
        m.add(lr)
    m.sub(loop_head("v_s", SH), loop)
    m.add("label l_brk__1")
    m.mk("after_loop", [("v_s", "nn")])
    m.add("goto l_end")
    finish(m, {})
    return m


def main_fn(cm=False, drop_entries=False):
    m = M(uni, MAIN, [], [("res", "Int")], reqs=[], enss=[rng("res")],
          comment="C/C++ function `main` (two entry lists, a shelf over no entries, two shelves over them, shelves_dispose)",
          structs="")
    m.cmode = cm
    for n in ("v_e1", "v_e2", "v_s", "v_z"):
        m.var(n)
    m.add("v_e1 := null", "v_e2 := null", "v_s := null", "v_z := null")
    for dst, k in (("v_e1", 1), ("v_e1", 2), ("v_e2", 3)):
        t = m.tmp()
        m.call_unit(PUSH, [dst, str(k)], dst, EN, dst=t)
        m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"{dst} := {t}")
    m.mk("after_pushes", [("v_e1",), ("v_e2",)])
    for ent in ("v_z", "v_e1", "v_e2"):
        if drop_entries and ent == "v_e2":
            # the second entry list never reaches a shelf
            continue
        t = m.tmp()
        m.add(fod("v_s", SH, "call"))
        m.add(fod(ent, EN, "call"))
        m.add(pair_row("v_s", ent))
        m.add(f"{t} := {SPUSH}(v_s, {ent})")
        m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_s := {t}")
        m.mk("after_shelf_push_" + ent, [("v_s",)])
    m.call_unit(SDISP, ["v_s"], "v_s", SH)
    m.mk("end")
    m.add("res := 0", "goto l_end")
    if drop_entries:
        m.add("assert false", "label l_end")
        lr = leak_rows(PREDS, {})
        lr[1] += " //@LEAK"
        m.add(lr)
    else:
        finish(m, {})
    return m


def mk(fname, desc, expects, ms):
    f = Fixture(uni, fname, desc, expects)
    f.add(trusted(uni, ["entry", "shelf"]))
    for m in ms:
        f.add(m.render())
    f.write()


def build():
    base = lambda cm=False: [entry_push(cm), entries_dispose(cm), shelf_push(cm), shelves_dispose(cm), main_fn(cm)]
    mk("s59_n_shelves.vpr",
       ["S59 (n) a link into another cycle: (E)'s shelf over a plain entry list (entries without payload). entry_push, entries_dispose (predicate loop), shelf_push (two instances of two node predicates in one requires; the pair row between them), shelves_dispose (a predicate loop that hands each shelf's entries, a variable its body declares, to entries_dispose), main (one shelf over no entries, two over entry lists). Expected: verified."],
       [], base())
    mk("s59_n_shelf_entries_leak_fail.vpr",
       ["S59 (n) twin: shelves_dispose frees each shelf without handing its entries to entries_dispose. Expected: the leak row of the PL_entry instance at the loop's back edge alone."],
       [("LEAK", "assert:assertion.false")], [entry_push(), entries_dispose(), shelf_push(), shelves_dispose(hand_entries=False, mark_leak=True), main_fn()])
    mk("s59_n_main_drops_entries_fail.vpr",
       ["S59 (n) twin: main never puts the second entry list on a shelf. Expected: the leak row of the PL_entry instance at main's end alone."],
       [("LEAK", "assert:assertion.false")], [entry_push(), entries_dispose(), shelf_push(), shelves_dispose(), main_fn(drop_entries=True)])
    f = Fixture(uni, "s59_c_n_feasible_fail.vpr",
                ["S59 (c) feasibility rows of (n): `assert false` markers (each in a branch on a fresh Bool) after every contract and invariant of (n), each link null and not. Expected: every marker fails (the controls, a null result under `res != null`, are not markers)."],
                "ALL")
    f.add(trusted(uni, ["entry", "shelf"]))
    for m in base(True):
        f.add(m.render())
    f.write()


if __name__ == "__main__":
    build()
