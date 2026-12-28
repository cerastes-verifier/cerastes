#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool ordered_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y); }
struct S { int n; struct P v[3]; };
static const struct S K = {3, {{1, 2}, {3, 4}, {5, 50}}};
int e(const struct P *p, const struct S *s)
  CERASTES_REQUIRES(cerastes_reads(*s) && s->n == 3 && cerastes_reads_range(p, 3) && cerastes_forall(ordered_at, p, 3))
  CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads_range(p, 3) && r == s->n);
void h(void) { e(K.v, &K); CERASTES_CHECK(false); } // F
