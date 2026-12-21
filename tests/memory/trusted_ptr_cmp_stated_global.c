// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a STATED occurrence by a global's address beside a `reads` operand: `reads(*a)` shows `a` is inside its object and `&g` is a global's address, so `r == (a == &g)` stands; the caller learns `is_g(&g) == 1` under `owns(g)` (the model does not tell a local from a global by address, so no `== 0` case)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int g;

bool is_g(int *a)
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, cerastes_reads(*a) && r == (a == &g));

int global_is_g(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 1)
{
  bool s = is_g(&g);
  return s ? 1 : 0;
}
