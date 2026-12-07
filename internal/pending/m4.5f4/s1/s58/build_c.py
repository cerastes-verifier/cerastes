#!/usr/bin/env python3
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen58 as G
from gen58 import finalize, after
A = "assert:assertion.false"


def common():
    return [G.predicate_list(), G.create_stack(), G.push(), G.stack_dispose()]


def build_bad(specs=None):
    specs = specs if specs is not None else {
        "leaf_in_site": [(A, after("method f_bad_leaf_in_site__15", "assert loc(member(v_s__0, 0), 0).d_ptr_struct_0_node ==> ", 1), 1),
                         (A, after("method f_bad_leaf_in_site__15", "assert (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 1), 0).v_int)", 1), 1)],
        "next_itself": [(A, after("method f_bad_next_itself__16", "assert (v_n__0 != null) ==> (perm(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node)) >= write)"), 1)],
        "second_site": [(A, after("method f_bad_second_site__17", "!= block_of(v_b__1)"), 1)],
        "two_instances": [(A, after("method f_bad_two_instances__18", "assert v_h__1 != v_h__1"), 1)]}
    P = G.B.prelude()
    W = G.wf_all() + G.wf_bad()
    finalize("s58_c_leaf_in_site_fail.vpr", specs.get("leaf_in_site", []),
             "S58 (c) bad state: the list leaf s->head points into its own site's block (a hand-written store of s into s->head; the value rule passes, the block is held): stack_push's call rows fold the list over s on demand and the fold's node-shape row fails (permission); Silicon's own checks never run", common() + [G.bad_leaf_in_site(), P, W])
    finalize("s58_c_next_itself_fail.vpr", specs.get("next_itself", []),
             "S58 (c) bad state: a node whose next is itself (`n->next = n`, the value rule passes: the block is held); the written fold's nested held row fails (permission): the list n->next owns is n itself, not held", common() + [G.bad_next_itself(), P, W])
    finalize("s58_c_second_site_fail.vpr", specs.get("second_site", []),
             "S58 (c) bad state: a->next = b with both nodes held as block sites, then touch2(a, b) (two sites, each with the list its next owns): the separation row of the list over a->next against the site b fails (permission), before Silicon's own exhale", common() + [G.touch2_decl(), G.bad_second_site(), P, W])
    finalize("s58_c_two_instances_fail.vpr", specs.get("two_instances", []),
             "S58 (c) bad state: two list instances over one list (two_lists(h, h) with h = s->head): the pair row a != b (strict) fails (permission)", common() + [G.two_lists_decl(), G.bad_two_instances(), P, W])


if __name__ == "__main__":
    build_bad()
