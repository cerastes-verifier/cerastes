import os
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REV = open(os.path.join(R, "src_c/rev.body")).read().rstrip("\n") + "\n"
def rep(s, a, b):
    assert s.count(a) == 1, a
    return s.replace(a, b)
def drop_fold(s):
    L = s.split("\n")
    a = next(i for i, l in enumerate(L) if l == "  v_m__2 := null")
    b = next(i for i, l in enumerate(L) if i > a and l == "    fold acc(P_nodes__1(v_m__2), write)")
    return "\n".join(L[:a + 1] + L[b + 1:])
FIRST = "unfolding acc(P_stack__3(p_s__0), wildcard) in loc(member(p_s__0, 0), 0).v_ptr_struct_0_node"
REQ = "  requires ((p_s__0 != null) && acc(P_stack__3(p_s__0), write)) && acc(lvloc(block_of(p_s__0)).lv, write)\n"
NOFOLD = drop_fold(REV)
ONE = rep(NOFOLD, REQ, REQ + "  requires " + FIRST + " == null\n")
EQ = rep(rep(NOFOLD, REQ, REQ + "  requires " + FIRST + " != null\n"), "  v_m__2 := null\n", "  v_m__2 := v_n__1\n")
FIX = {
 "s60_c_reverse": (REV, ["S60 (c): reverse.c's loop in the emitted form of record 0074 item 10 with the value content left out (s60_a_reverse_loop has it): stack_reverse unfolds stack(s), the user's `fold nodes(m)` with m null stands before the loop (its row asserts, then the fold), the loop invariant names the instances P_nodes(n) and P_nodes(m), the entry rows and the back-edge rows are the pair row `(n != m) || (n == null)` and the counted held row `perm(P_nodes(m)) >= ((n == m) ? 2 * write : write)`, no fold is inserted by the encoder, the ensures names stack and not nodes, the end leak rows (`forperm x: Ref [P_nodes(x)] :: false`) hold."], "verified"),
 "s60_c_false_after_entry_fail": (rep(REV, "  while (true)\n", "    assert false\n  while (true)\n"), ["S60 (c) twin of s60_c_reverse: `assert false` after the entry rows: the rows are not vacuous (the state before the loop is reachable); fails at the assert."], "error"),
 "s60_c_false_in_loop_fail": (rep(REV, "    assert forperm t: Ref [t.tok] :: false\n    assert forperm x: Ref [P_nodes__1(x)] :: (x == v_n__1) || (x == v_m__2)\n", "    assert false\n    assert forperm t: Ref [t.tok] :: false\n    assert forperm x: Ref [P_nodes__1(x)] :: (x == v_n__1) || (x == v_m__2)\n"), ["S60 (c) twin of s60_c_reverse: `assert false` after the back-edge rows: the back-edge state is reachable (the rows before it are not vacuous); fails at the assert."], "error"),
 "s60_c_equal_not_null_fail": (EQ, ["S60 (c) twin of s60_c_reverse: m is set to n and n is not null (a requires), no fold: both loop instances name the same non-null instance; the pair row `(n != m) || (n == null)` fails at the entry (the counted row fails too, it is the next assert)."], "error"),
 "s60_c_one_instance_fail": (ONE, ["S60 (c) twin of s60_c_reverse: the user's `fold nodes(m)` is left out and the stack's first node is null (a requires): n == m == null, the invariant names P_nodes(null) twice and one instance is held; the pair row holds (n == null) and the counted held row `perm(P_nodes(m)) >= 2 * write` fails at the entry."], "error"),
}
