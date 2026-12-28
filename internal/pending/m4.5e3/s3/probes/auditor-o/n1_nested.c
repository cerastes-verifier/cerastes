#include "common.h"
// outer loop writes y, inner loop claims y kept since entry: must FAIL at inner invariant entry
void inner_entry(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 7;
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && 0 <= i && i < n && cerastes_forall(kept_y, p, n))
    CERASTES_DECREASES(n - j)
    while (j < n) {
      p[j].x = 0;
      j = j + 1;
    }
    i = i + 1;
  }
}
// second loop after a first that writes y
void second_loop(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = 7; i = i + 1; }
  i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
