#!/usr/bin/env python3
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen58 import *
import gen58

A = "assert:assertion.false"


def build_all():
    finalize("s58_a_stack.vpr", [], "S58 (a) the consumer whole (port.md): the list predicate PL, create_stack, stack_push, stack_pop, nodes_dispose, stack_dispose (the dispose loop with its `requires` site framed around it), main; units beside their sites, the separation rows, the folds on demand at calls and returns, the guarded inserted unfolds, the value rule, the leak rows with the null exemption, every function with its wf method. Expected: verified, no warning", parts_a())
    finalize("s58_a_pop_drops_rest_fail.vpr", [(A, after("method f_stack_pop__3", "assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == exm_L0__0)"), 1)],
             "S58 (a) twin: stack_pop stores NULL into s->head instead of head->next, the rest of the list stays held (a pop that drops the rest): the predicate leak row at the function's end fails (leak)", parts_a(pop_kw="drops_rest"))
    finalize("s58_a_free_only_fail.vpr", [(A, after("method f_stack_dispose__5", "assert forperm x: Ref [PL_node__0(x)] :: (x == null) || false"), 1)],
             "S58 (a) twin: stack_dispose is `free(s)` only (a free(s) that drops the list): the list over s->head is still held, the predicate leak row at the function's end fails (leak)", parts_a(disp_kw="free_only"))
    finalize("s58_a_store_neither_fail.vpr", [(A, after("method f_stack_push__2", "assert false"), 1)],
             "S58 (a) twin: stack_push stores n + 1 (one past the node, not the start of a block, no list held) into n->next: the value rule's row fails (permission)", parts_a(push_kw="neither"))
    finalize("s58_a_use_after_dispose_fail.vpr", [(A, after("method f_main__6", "assert !((perm(loc(block_of(v_s__0), (-1)).tok) != write) || (!loc(block_of(v_s__0), (-1)).tok))", 5), 1)],
             "S58 (a) twin: main calls stack_pop(s) after stack_dispose(s): the site's token row at the call fails (permission)", parts_a(main_kw="use_after_dispose"))

if __name__ == "__main__":
    build_all()


def build_peek():
    finalize("s58_a_two_nodes_open_fail.vpr", [(A, after("method f_peek_two__12", "assert (p_n__0 != null) ==> (perm(PL_node__0(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node)) >= write)"), 1)],
             "S58 (a) twin: peek_two opens two nodes (the inserted unfold before n->next and before m->value) and hands the list back at its return with the second still open: the fold on demand folds one node deep, its nested held row fails (permission: write CERASTES_FOLD for the nodes beyond)", parts_peek(False))
    finalize("s58_a_two_nodes_fold.vpr", [], "S58 (a) the same with a written CERASTES_FOLD(cerastes_owns_block(m)) before the hand-over (item 9: 0070's fold statement over the list instance, with its rows): the fold on demand has only one node to close. Expected: verified", parts_peek(True))


def build_feas():
    import gen58 as G
    G.FEAS = True
    G._nd.clear(); G._marks.clear()
    parts = G.parts_a()
    marks = list(G._marks)
    specs = [(A, (lambda m: (lambda lines: next(i for i, l in enumerate(lines) if l.strip() == m) + 3))(m), 1) for m, err in marks if err]
    finalize("s58_c_feasible_a_fail.vpr", specs,
             f"S58 (c) feasibility of (a): an `assert false` marker (behind an unconstrained Bool, so one run checks them all) after every contract and invariant of s58_a_stack.vpr, the list leaf null and not: {len(specs)} markers fail (one error each, a feasible state), {len(marks) - len(specs)} are infeasible by the contract (no error)", parts)
    G._nd.clear(); G._marks.clear()
    parts = [G.predicate_list(), G.nodes_dispose("base"), G.prelude_node(), G.wf_ndispose()]
    marks = list(G._marks)
    specs = [(A, (lambda m: (lambda lines: next(i for i, l in enumerate(lines) if l.strip() == m) + 3))(m), 1) for m, err in marks if err]
    finalize("s58_c_feasible_m_fail.vpr", specs,
             f"S58 (c) feasibility of (m): the same markers in s58_m_dispose.vpr (the requires, the loop's invariant at the body's start, after the loop): {len(specs)} markers fail", parts)
    G.FEAS = False


def build_bad():
    import gen58 as G
    base = [G.predicate_list(), G.create_stack(), G.push(), G.stack_dispose(), G.B.prelude()]
    def mk(name, what, extra, spec):
        finalize(name, spec, what, [G.predicate_list(), G.create_stack(), G.push(), G.stack_dispose()] + extra + [G.B.prelude(), G.wf_all()])
    return mk
