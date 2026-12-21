// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_chain.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the check made wrong: `l < a + 1` where the contract only gives `l < a + 3`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: check at the marked line
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n);

int use(void)
{
  int a[3] = {1, 2, 3};
  int *l = last(a, 3);
  CERASTES_CHECK(a <= l && l < a + 1);  // <- here
  (void)l;
  return a[0];
}
