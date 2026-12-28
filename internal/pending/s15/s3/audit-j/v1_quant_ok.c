#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool ordered_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y); }
struct S { int n; struct P v[1]; };
static const struct S K = {1, {{1, 2}}};
int e(const struct P *p, const struct S *s)
  CERASTES_REQUIRES(cerastes_reads(*s) && s->n == 1 && cerastes_reads_range(p, 1) && cerastes_forall(ordered_at, p, 1))
  CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads_range(p, 1) && r == s->n);
void h(void) { int r = e(K.v, &K); CERASTES_CHECK(r == 1); }
