#include "h.h"
void f(struct B *p, int n, const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_owns_range(p, n) && n > 1)
{
  keep_slot(&s->a[0]);
  struct B t = *s;
  CERASTES_CHECK(t.a[3] == s->a[2]); // false: L7
}
