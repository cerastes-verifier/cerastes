FIX = "swap.vpr"
M = {}
def _dels(a, b):
    return [("del", n) for n in range(a, b + 1)]
M["real_base"] = []
# let-x: swap (the encoder's real output of tests/memory/pred_swap_two_instances.c) returns c1's instance under the let-bound name `x`, keeps c2's; main no longer disposes c2
_letx = "  ensures let x == (p_c1__0) in true && x != null && acc(P_cell__1(x), write) && acc(lvloc(block_of(x)).lv, write)"
M["real_L1_let_xx"] = [("set", 147, _letx), ("set", 207, "  assert forperm x: Ref [P_cell__1(x)] :: x == x")] + _dels(255, 260)
M["real_L1_control"] = [("set", 147, "  ensures ((p_c1__0 != null) && acc(P_cell__1(p_c1__0), write)) && acc(lvloc(block_of(p_c1__0)).lv, write)"),
                        ("set", 207, "  assert forperm x: Ref [P_cell__1(x)] :: x == p_c1__0")] + _dels(255, 260)
# 00: the body names member 0 twice (`0` and `00`); consumers only; a planted `assert false` after dispose's unfold
_L = "loc(member(p, 00), 0)"
_tail = f" && (len(member(p, 00)) == 1) && acc({_L}.v_int) && acc({_L}.d_int) && ({_L}.d_int ==> (((-2147483648) <= {_L}.v_int) && ({_L}.v_int <= 2147483647))) && {_L}.d_int"
_consumer_only = _dels(289, 296) + _dels(210, 268) + _dels(34, 78)
_af = [("ins", 126, ["  assert false"], [(1, "assert.failed", "internal", "internal check: probe")])]
M["real_F00_af"] = _consumer_only + _af + [("sub", 31, ") && loc(member(p, 0), 0).d_int", ") && loc(member(p, 0), 0).d_int" + _tail)]
M["real_F00_control"] = _consumer_only + _af
