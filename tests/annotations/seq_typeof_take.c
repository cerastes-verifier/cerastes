// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 2, the typeof copies: a `pure` function's application (a nullary one, `tbl()`, and one over an argument, `same(s)`) as the operand of `cerastes_seq_take` in a pure body, a `requires`, an `ensures`, a `check` and a loop invariant is excused (the macro's own `__typeof__(a)` copy)
// Pre-registered from record 0074 item 2 ("The typeof copies"), before any run: verifies in both modes; no `spec_call_in_code`, in a pure body, a requires, an ensures, a check and a loop invariant (twins: negative/seq_typeof_in_code.c, seq_typeof_in_type.c, seq_typeof_hand_*.c)
// Corrected before its first run (question 160, il-analyst report 3): in a function's well-formedness check and in a `pure` body's definition check an application is known only through its callee's `ensures` (record 0062 item 8, unchanged by 0074 item 4), so ``tbl` (`ensures` its value) and `same` (`ensures` its result is its argument)` states what the contract and the body below rely on; a `check` and a loop invariant unfold the real function and needed nothing
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
    CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))
{
  return cerastes_seq_of(int, 5, 6, 7);
}

CERASTES_PURE cerastes_seq(int) same(cerastes_seq(int) s)
    CERASTES_ENSURES(r, r == s)
{
  return s;
}

CERASTES_PURE bool take_in_body(cerastes_seq(int) s)
    CERASTES_REQUIRES(2 <= cerastes_seq_len(s))
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_len(cerastes_seq_take(same(s), 2)) == 2 && cerastes_seq_take(tbl(), 2) == cerastes_seq_of(int, 5, 6);
}

int take_in_contract(void)
    CERASTES_REQUIRES(cerastes_seq_len(cerastes_seq_take(same(tbl()), 2)) == 2)
    CERASTES_ENSURES(r, r == 3 && cerastes_seq_take(same(tbl()), 1) == cerastes_seq_of(int, 5))
{
  CERASTES_CHECK(cerastes_seq_take(same(tbl()), 3) == tbl());
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_seq_take(tbl(), 2) == cerastes_seq_of(int, 5, 6) && cerastes_seq_len(cerastes_seq_take(same(tbl()), 2)) == 2)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return i;
}
