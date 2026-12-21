// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a member of the result designated by a global's address (`r.q == &g`, as the rejected restrict_body_callee_pointer.c has): a designation of an output (a member of the result) against an input (a global's address), accepted; the caller reads `g` through `h.q`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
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
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 3)
{
  g = 3;
  struct H h = geth();
  return *h.q;
}
