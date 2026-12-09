#!/usr/bin/env python3
"""S59 (p): program (E), entries that each own a record (a payload clause in the node predicate)."""
from lib2 import *

uni = U(St("record", 0, [Mem("id", "int"), Mem("score", "int")]),
        St("entry", 1, [Mem("next", "link", "entry"), Mem("rec", "pay", "record"), Mem("key", "int")]))
RE, EN = uni["record"], uni["entry"]
PREDS = [EN]
PUSH, POP, EDISP, MAIN = "f_entry_push__1", "f_entry_pop__2", "f_entries_dispose__3", "f_main__4"


def finish(m, exempt):
    m.add("assert false", "label l_end", leak_rows(PREDS, exempt))


def ret_result(m, val, S=EN, nonnull=True, **kw):
    m.copy_ptr("res", val)
    m.add(f"assert {wfs('res', S)}")
    m.add(fod("res", S, "return", **kw))
    if nonnull:
        m.add("assert res != null")
    m.add("goto l_end")


def loop_head(v, S):
    return f"while (true)\n  invariant {wfs(v, S)}\n  invariant {unit(v, S)}\n  decreases {S.pred}({v})\n{{"


def entry_push(cm=False, skip_score=False, name=PUSH):
    m = M(uni, name, [("p_rest", "Ref"), ("p_key", "Int"), ("p_id", "Int")], [("res", "Ref")],
          reqs=[rng("p_key"), rng("p_id"), wfs("p_rest", EN), unit("p_rest", EN)],
          enss=[wfs("res", EN), unit("res", EN), "res != null"],
          comment="C/C++ function `entry_push` (the record's block is stored into e->rec: record 0055 item 4's value rule)",
          structs=f"p_rest={EN.tag} res={EN.tag}")
    m.cmode = cm
    for n in ("v_rest", "v_e", "v_rec"):
        m.var(n)
    for n in ("v_key", "v_id"):
        m.var(n, "Int")
    m.add("v_rest := p_rest", "v_key := p_key", "v_id := p_id")
    m.mk("start", ["p_rest"])
    m.malloc("v_e", EN)
    m.malloc("v_rec", RE)
    m.store_int("v_rec", RE, 0, "v_id")
    if not skip_score:
        m.store_int("v_rec", RE, 1, "0")
    m.store_ptr("v_e", EN, 0, "v_rest")
    m.store_ptr("v_e", EN, 1, "v_rec")
    m.store_int("v_e", EN, 2, "v_key")
    m.mk("before_ret")
    ret_result(m, "v_e")
    finish(m, {"entry": ["res"]})
    return m


def entry_pop(cm=False, free_rec=True):
    m = M(uni, POP, [("p_e", "Ref")], [("res", "Ref")],
          reqs=[wfs("p_e", EN), unit("p_e", EN), "p_e != null"], enss=[wfs("res", EN), unit("res", EN)],
          comment="C/C++ function `entry_pop` (after the inserted unfold the record's block is at top level: free(rec) finds it)",
          structs=f"p_e={EN.tag} res={EN.tag}")
    m.cmode = cm
    for n in ("v_e", "v_next", "v_rec"):
        m.var(n)
    m.add("v_e := p_e")
    m.mk("start", [("p_e",)])
    m.add(unfold_ins("v_e", EN))
    m.mk("after_unfold")
    m.load_ptr("v_next", "v_e", EN, 0)
    m.add(unfold_ins("v_e", EN))
    m.load_ptr("v_rec", "v_e", EN, 1)
    m.mk("rec", ["v_rec"])
    if free_rec:
        m.free("v_rec", RE)
    m.add(unfold_ins("v_e", EN))
    m.free("v_e", EN)
    m.mk("before_ret", ["v_next"])
    ret_result(m, "v_next", nonnull=False)
    finish(m, {"entry": ["res"]})
    return m


def entries_dispose(cm=False, free_rec=True, mark_tok=False, name=EDISP):
    m = M(uni, name, [("p_e", "Ref")], [], reqs=[wfs("p_e", EN), unit("p_e", EN)], enss=[],
          comment="C/C++ function `entries_dispose` (a predicate loop: the body declares next and rec; free(rec) then free(e); the measure PL_entry(e), implied)",
          structs=f"p_e={EN.tag}")
    m.cmode = cm
    for n in ("v_e", "v_next", "v_rec"):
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
        m.load_ptr("v_rec", "v_e", EN, 1)
        if free_rec:
            m.free("v_rec", RE)
        m.add(unfold_ins("v_e", EN))
        m.free("v_e", EN)
        m.copy_ptr("v_e", "v_next")
        m.add(fod("v_e", EN, "back edge"))
        lr = leak_rows(PREDS, {"entry": ["v_e"]})
        if mark_tok:
            lr[0] += " //@TOK"
        m.add(lr)
    m.sub(loop_head("v_e", EN), loop)
    m.add("label l_brk__1")
    m.mk("after_loop", [("v_e", "nn")])
    m.add("goto l_end")
    finish(m, {})
    return m


def main_fn(cm=False, share=False):
    m = M(uni, MAIN, [], [("res", "Int")], reqs=[], enss=[rng("res")],
          comment="C/C++ function `main` (two pushes, a pop, the rest disposed)" if not share else
          "C/C++ function `main` (two entries that share one record: e2->rec = e1->rec after the unfold of e1)",
          structs="")
    m.cmode = cm
    for n in ("v_e", "v_e2", "v_r"):
        m.var(n)
    m.add("v_e := null", "v_e2 := null")
    if not share:
        for k, i in ((1, 10), (2, 20)):
            t = m.tmp()
            m.call_unit(PUSH, ["v_e", str(k), str(i)], "v_e", EN, dst=t)
            m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_e := {t}")
        m.mk("after_pushes", [("v_e",)])
        t = m.tmp()
        m.call_unit(POP, ["v_e"], "v_e", EN, dst=t)
        m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_e := {t}")
        m.mk("after_pop", ["v_e"])
        m.call_unit(EDISP, ["v_e"], "v_e", EN)
        m.mk("end")
        m.add("res := 0", "goto l_end")
        finish(m, {})
        return m
    # the shared record
    t = m.tmp()
    m.call_unit(PUSH, ["v_e", "1", "10"], "v_e", EN, dst=t)
    m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_e := {t}")
    m.add(unfold_ins("v_e", EN))
    m.load_ptr("v_r", "v_e", EN, 1)
    t = m.tmp()
    m.add("v_e2 := null")
    m.call_unit(PUSH, ["v_e2", "2", "20"], "v_e2", EN, dst=t)
    m.add(f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"v_e2 := {t}")
    m.add(unfold_ins("v_e2", EN))
    # free the second entry's own record first, then share the first entry's record into it
    t2 = m.tmp()
    m.load_ptr(t2, "v_e2", EN, 1)
    m.free(t2, RE)
    m.store_ptr("v_e2", EN, 1, "v_r")
    m.call_unit(EDISP, ["v_e"], "v_e", EN, mark="DISP1")
    m.call_unit(EDISP, ["v_e2"], "v_e2", EN, marks={"paytok1": "ROW"}, mark="DISP2")
    m.add("res := 0", "goto l_end")
    finish(m, {})
    return m


def mk(fname, desc, expects, ms, uni_=None, names=None):
    f = Fixture(uni, fname, desc, expects)
    f.add(trusted(uni, names or ["record", "entry"]))
    for m in ms:
        f.add(m.render())
    f.write()


def two_payloads(share=False, psib=True, skip=False):
    u2 = U(St("record", 0, [Mem("id", "int"), Mem("score", "int")]),
           St("entry2", 1, [Mem("next", "link", "entry2"), Mem("a", "pay", "record"), Mem("b", "pay", "record"), Mem("key", "int")]))
    E2 = u2["entry2"]
    R2 = u2["record"]
    m = M(u2, "f_entry2_push__1", [("p_rest", "Ref"), ("p_key", "Int")], [("res", "Ref")],
          reqs=[rng("p_key"), wfs("p_rest", E2), unit("p_rest", E2)], enss=[wfs("res", E2), unit("res", E2), "res != null"],
          comment="C/C++ function `entry2_push` (a node with two payload members of one pointee type)",
          structs=f"p_rest={E2.tag} res={E2.tag}")
    for n in ("v_rest", "v_e", "v_a", "v_b"):
        m.var(n)
    m.var("v_key", "Int")
    m.add("v_rest := p_rest", "v_key := p_key")
    m.malloc("v_e", E2) if False else None
    # the generic M.malloc uses the structure's name
    m.malloc("v_e", E2)
    m.malloc("v_a", R2)
    m.store_int("v_a", R2, 0, "1")
    m.store_int("v_a", R2, 1, "2")
    if share:
        m.copy_ptr("v_b", "v_a")
    else:
        m.malloc("v_b", R2)
        m.store_int("v_b", R2, 0, "3")
        m.store_int("v_b", R2, 1, "4")
    m.store_ptr("v_e", E2, 0, "v_rest")
    m.store_ptr("v_e", E2, 1, "v_a")
    m.store_ptr("v_e", E2, 2, "v_b")
    m.store_int("v_e", E2, 3, "v_key")
    m.copy_ptr("res", "v_e")
    m.add(f"assert {wfs('res', E2)}")
    m.add(fod("res", E2, "return", marks={"psib12": "SIB"}, psib=psib))
    m.add("assert res != null", "goto l_end", "assert false", "label l_end", leak_rows([E2], {"entry2": ["res"]}))
    return u2, m


def build():
    base = lambda cm=False: [entry_push(cm), entry_pop(cm), entries_dispose(cm), main_fn(cm)]
    mk("s59_p_records.vpr",
       ["S59 (p) program (E): entries that each own a record. PL_entry carries the payload clause (`p.rec != null ==>` the record's block clause); entry_push (the record's block stored into e->rec), entry_pop and entries_dispose (the predicate loop that frees the record and the entry, measure PL_entry(e)), main. Expected: verified."],
       [], base())
    # twin: the record is not freed by the loop
    mk("s59_p_record_not_freed_fail.vpr",
       ["S59 (p) twin: the dispose loop frees the entry but not its record. Expected: the back edge's token row (`forperm t [t.tok] :: false`) alone."],
       [("TOK", "assert:assertion.false")], [entry_push(), entry_pop(), entries_dispose(free_rec=False, mark_tok=True), main_fn()])
    mk("s59_p_pop_leaks_record_fail.vpr",
       ["S59 (p) twin: entry_pop frees the entry but not its record. Expected: the token leak row at the method's end alone."],
       [("POPLEAK", "assert:assertion.false")], [entry_push(), mark_end(entry_pop(free_rec=False)), entries_dispose(), main_fn()])
    # twin: a record never written (score)
    ms = [entry_push(skip_score=True), entry_pop(), entries_dispose(), main_fn()]
    rec = ms[0]
    mk_marked("s59_p_record_unwritten_fail.vpr",
              ["S59 (p) twin: entry_push never writes the record's `score`. Expected: the payload's 'every cell has a value' row for `score` in the fold on demand at the return alone."],
              ms, "UNW")
    mk("s59_p_shared_record_fail.vpr",
       ["S59 (p) twin: two entries share one record (e2->rec = e1->rec after e1's unfold; e2's own record freed first); both are handed to entries_dispose. Expected: the payload's token row at the second hand-over (the first call consumes the record's block) alone."],
       [("ROW", "assert:assertion.false")], [entry_push(), entry_pop(), entries_dispose(), main_fn(share=True)])
    for fname, share, psib, desc, exp in [
        ("s59_p_two_payloads.vpr", False, True, "S59 (p) a node whose two payload members point to two different records (the sibling row passes). Expected: verified.", []),
        ("s59_p_two_payloads_shared_fail.vpr", True, True, "S59 (p) twin: one node whose two payloads share a block (b = a). Expected: the payload sibling row alone.", [("SIB", "assert:assertion.false")]),
        ("s59_p_two_payloads_shared_nosib_fail.vpr", True, False, "S59 (p) contrast: the same with the sibling row left out. Expected: Viper's own fold failure at the fold (no user row).", [("FOLD", "fold:insufficient.permission")]),
    ]:
        u2, m = two_payloads(share, psib)
        f = Fixture(u2, fname, [desc], exp)
        f.add(trusted(u2, ["record", "entry2"]))
        txt = "\n".join(m.render())
        if not psib:
            txt = txt.replace("\n  fold acc(PL_entry2__1(res), write)", "\n  fold acc(PL_entry2__1(res), write) //@FOLD").replace("\n    fold acc(PL_entry2__1(res), write)", "\n    fold acc(PL_entry2__1(res), write) //@FOLD")
        f.add(txt + "\n")
        f.write()
    f = Fixture(uni, "s59_c_p_feasible_fail.vpr",
                ["S59 (c) feasibility rows of (p): `assert false` markers (each in a branch on a fresh Bool) after every contract and invariant of (p), each link null and not (a null/non-null control is not a marker). Expected: every marker fails."],
                "ALL")
    f.add(trusted(uni, ["record", "entry"]))
    for m in base(True):
        f.add(m.render())
    f.write()


def mark_end(m):
    m.b = [l if "forperm t" not in l else l + " //@POPLEAK" for l in m.b]
    return m


def mk_marked(fname, desc, ms, tag):
    f = Fixture(uni, fname, desc, [(tag, "assert:assertion.false")])
    f.add(trusted(uni, ["record", "entry"]))
    for m in ms:
        txt = "\n".join(m.render())
        if m.name == PUSH:
            row = f"assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> (loc(member(loc(member(res, 1), 0).v_ptr_struct_0_record, 1), 0).d_int))"
            assert row in txt, "row not found"
            txt = txt.replace(row, row + f" //@{tag}")
        f.add(txt + "\n")
    f.write()


if __name__ == "__main__":
    build()
