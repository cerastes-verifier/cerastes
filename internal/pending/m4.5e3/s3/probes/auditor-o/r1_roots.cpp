#include "common.h"
// a reference to the parameter moves it
void by_ref(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(true)
{
  struct P *&r = p;
  r = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
