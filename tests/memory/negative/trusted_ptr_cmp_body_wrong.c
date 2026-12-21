// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_body.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the body returns `a != b` under the same contract: the body is checked against the contract, which a trusted contract is not
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the body's return
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(r, cerastes_owns_block(a) && cerastes_owns_block(b) && r == (a == b))
{
  return a != b;  // <- here
}
