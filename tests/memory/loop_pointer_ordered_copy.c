// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (c) (2240): no row stands at a copy, so an invariant that only orders the pointer stays enough where nothing demands well-formedness
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && p <= q && q <= p + n - 1)
  CERASTES_DECREASES(n - i)
  while (i < n - 1 && q < p + n - 1)
  {
    q++;
    i++;
  }
  int *r = q;
  return (int)(r - p);
}
