// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_result_member.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: `r == 4` where `g` holds 3 and `h.q` is `&g`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `through_member`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int g;

struct H {
  int *q;
};

struct H geth(void)
    CERASTES_ENSURES(r, r.q == &g);

int through_member(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 4)
{
  g = 3;
  struct H h = geth();
  return *h.q;  // <- here
}
