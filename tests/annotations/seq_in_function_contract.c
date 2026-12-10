// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 3: a sequence expression in an ordinary function's `requires` and `ensures` (over a nullary `pure` function that names a sequence)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
// Corrected before its first run (question 160, il-analyst report 3): in a function's well-formedness check and in a `pure` body's definition check an application is known only through its callee's `ensures` (record 0062 item 8, unchanged by 0074 item 4), so ``tbl` (`ensures` its value)` states what the contract and the body below rely on; a `check` and a loop invariant unfold the real function and needed nothing
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
    CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))
{
  return cerastes_seq_of(int, 5, 6, 7);
}

int second(void)
    CERASTES_ENSURES(r, cerastes_seq_len(tbl()) == 3 && r == cerastes_seq_at(tbl(), 1))
{
  return 6;
}

int caller(void)
    CERASTES_REQUIRES(cerastes_seq_at(tbl(), 0) == 5)
    CERASTES_ENSURES(r, r == 5)
{
  return 5;
}
