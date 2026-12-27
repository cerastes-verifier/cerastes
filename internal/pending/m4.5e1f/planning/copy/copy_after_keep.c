#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int first(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_slot(&s->a[1]);
  struct B t = *s;
  return t.a[0];
}
