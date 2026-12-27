#include "h.h"
void f(struct B *d, const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_owns(*d))
{
  keep_slot(&s->a[1]);
  *d = *s;
  CERASTES_CHECK(d->a[3] == s->a[3]);
}
