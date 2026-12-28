#include <cerastes.h>
#include <stddef.h>
struct P { int x; };
CERASTES_PURE bool pos_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 1 <= p[i].x; }
struct S { int n; struct P v[2]; };
static const struct S K = {2, {{1}, {3}}};
int e(const struct P *p, const struct S *s)
  CERASTES_REQUIRES(cerastes_reads(*s) && s->n == 2 && cerastes_reads_range(p, 2) && cerastes_forall(pos_at, p, 2))
  CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads_range(p, 2) && r == s->n);
void h(void) { int r = e(K.v, &K); CERASTES_CHECK(r == 2 && K.v[1].x == 3); }
