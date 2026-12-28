#include "common.h"
// nested loop that never writes y, wrong only in the after-state: y written after the inner loop
void good(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && 0 <= i && i < n && cerastes_forall(kept_y, p, n))
    CERASTES_DECREASES(n - j)
    while (j < n) { p[j].x = i; j = j + 1; }
    i = i + 1;
  }
}
void bad(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && 0 <= i && i < n && cerastes_forall(kept_y, p, n))
    CERASTES_DECREASES(n - j)
    while (j < n) { p[j].x = i; j = j + 1; }
    p[i].y = p[i].y + 1;
    i = i + 1;
  }
}
