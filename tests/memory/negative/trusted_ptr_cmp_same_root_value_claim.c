// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_same_root.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the value claim made wrong: `eq_off(a, 3, 2)` is false (`p + 1 == p + 2` fails), so `r == 1` is not proved
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: postcondition at the return
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool eq_off(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == (p + 1 == p + i));

int use_eq_off(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  bool s = eq_off(a, 3, 2);
  return s ? 1 : 0;  // <- here
}
