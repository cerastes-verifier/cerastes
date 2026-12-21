// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a declaration with a body in the unit is not trusted: the contract `r == (a == b)` with only `owns_block` atoms (not a stated form) is the refused value occurrence of reject_trusted_ptr_cmp_owns_block.c for a bodiless function, and here it is accepted because the body proves it (the body's comparison carries its row)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes (UNSURE: whether the body's `a == b` row holds under `owns_block` only; the first run may correct an expect line, question 160, with the reason in this header)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(r, cerastes_owns_block(a) && cerastes_owns_block(b) && r == (a == b))
{
  return a == b;
}
