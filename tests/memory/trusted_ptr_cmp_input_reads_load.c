// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the orchestrator's item (3): a pointer read after the call through a place the `requires` does not own (`*pp` under `reads(*pp)`: the function cannot change it) is an input of a designation: `r == *pp`; the caller reads `x` through the result of `load(&p)` with `p == &x`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *load(int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && r == *pp);

int through_load(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 5;
  int *p = &x;
  int *q = load(&p);
  return *q;
}
