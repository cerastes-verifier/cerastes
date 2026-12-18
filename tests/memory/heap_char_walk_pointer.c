// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) with 0065 item 19 and item 13 narrowed (heap_array_walk_pointer.c for `char`): `char *q = p` copies the pointer to a `malloc(n)` block, a `for` loop stepped by `i++, q++` writes `*q = 0` with the counter invariant `q == p + i`, the quantified `zero_at(p, i)` and `0 <= i <= n`, then `p[n - 1]` is read through `p` and `free(p)` consumes the whole block
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: as heap_array_walk_pointer.c (a copy of a heap pointer local stepped in the loop may draw a false alarm: then a pin, M8)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool zero_at(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

int walk_zero(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  char *q = p;
  int i = 0;
  CERASTES_INVARIANT(q == p + i && 0 <= i && i <= n && cerastes_forall(zero_at, p, i))
  CERASTES_DECREASES(n - i)
  for (; i < n; i++, q++) {
    *q = 0;
  }
  int s = 0;
  if (n > 0) {
    s = p[n - 1];
  }
  free(p);
  return s;
}
