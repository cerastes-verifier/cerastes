#include "h.h"
#include <string.h>
void g(struct P *p, struct P *s, int n) CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_reads(*s) && s->x == -1 && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_reads(*s) && cerastes_forall(x_nonneg, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { memcpy(&p[i], s, sizeof(struct P)); i = i + 1; } }
