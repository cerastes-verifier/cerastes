#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

int total(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == s->n)
{
  return s->n;
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_slot(&s->a[1]);
  keep_slot(&s->a[1]);
  total(s);
}
