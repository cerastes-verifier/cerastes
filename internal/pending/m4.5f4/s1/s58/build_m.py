#!/usr/bin/env python3
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen58 import *
import gen58

T = "termination:tuple.false"
DEC = after("method f_nodes_dispose__4", f"decreases {PL}(v_n__0)")


def build_all():
    finalize("s58_m_dispose.vpr", [], "S58 (m) the dispose loop of nodes_dispose in cerastes's loop shape (`while (true)`, `goto`): the list instance over n as the loop's unit, the guarded inserted `unfold` before `n->next` and before `free(n)`, `free`, the folds on demand at the entry and the back edge (no-ops here), the back-edge rows with the null exemption, `decreases PL(n)` implied by the invariant. Expected: verified, no import", parts_m("base"))
    finalize("s58_m_entry_open.vpr", [], "S58 (m) variant: the list is open at the loop's entry (an `if (n != NULL)` before the loop reads n->value: the inserted unfold opens it on that path), so the loop's entry fold on demand closes it one node deep. Expected: verified", parts_m("entry_open"))
    finalize("s58_m_backedge_open.vpr", [], "S58 (m) variant: the list is open at the back edge (the body reads the new n->value before the iteration ends: the inserted unfold opens it, the fold on demand at the back edge closes it, a body that folds the next node again, silicon.md section 6 item 3). Expected: recorded either way (see the report)", parts_m("backedge_open"))
    finalize("s58_m_never_opens_fail.vpr", [(T, DEC, 1)], "S58 (m) twin: a body that never opens the list (it reads nothing of it and leaves n): no nested fact, the measure does not decrease (termination)", parts_m("never_opens"))
    finalize("s58_m_leaves_n_fail.vpr", [(T, DEC, 1)], "S58 (m) twin: a body that opens the list (reads n->next) but leaves n in place: the fold on demand at the back edge closes it again, the measure does not decrease (termination)", parts_m("leaves_n"))

if __name__ == "__main__":
    build_all()

def build_extra():
    gen58.NO_BACK_FOLD = True
    finalize("s58_m_backedge_open_nofold_fail.vpr", [("assert:assertion.false", after("method f_nodes_dispose__4", f"assert perm({PL}(v_n__0)) >= write", 2), 1)],
             "S58 (m) twin: the list is open at the back edge and the fold on demand there is left out: the back edge's held row fails (permission). Shows that the folds on demand of s58_m_backedge_open.vpr run", gen58.parts_m("backedge_open"))
    gen58.NO_BACK_FOLD = False
