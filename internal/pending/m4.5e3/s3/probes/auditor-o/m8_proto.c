#include "common.h"
// prototype and definition name the two pointers crosswise
void f(struct P *a, struct P *b, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads_range(b, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_reads_range(b, n));
void f(struct P *b, struct P *a, int n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, b, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { b[i].y = a[i].y; i = i + 1; }
}
