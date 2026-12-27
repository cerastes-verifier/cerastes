#include "h.h"
static const int K[4] = {1, 2, 3, 4};
void f(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_slot(&s->a[0]);
  struct B t = *s;
  CERASTES_CHECK(t.a[3] == K[2]); // false: L8
}
