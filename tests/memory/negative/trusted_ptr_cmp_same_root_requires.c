// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_same_root.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the same-root `requires` with `n == 1`: the call fails `n > 1` (the pointer part `&p[1] != p` holds in the model whenever it is formed)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: precondition at the call
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int differ(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && &p[1] != p)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 1);

int use_differ(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[1] = {1};
  return differ(a, 1);  // <- here
}
