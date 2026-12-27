#include "h.h"
void f(struct B *p, int n, const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_owns_range(p, n) && n > 1)
{
  keep_slot(&s->a[1]);
  p[0] = *s;
  CERASTES_CHECK(p[0].a[3] == s->a[3]);
}
