#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[3];
  char c[2];
};

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(struct B *d, const struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*d))
    CERASTES_ENSURES(cerastes_owns(*d))
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_slot(&s->a[1]);
  keep_slot(&s->a[1]);
  struct B t = *s;
  *d = *s;
}

static struct B gb;

void g(void)
    CERASTES_REQUIRES(cerastes_reads(gb))
{
  keep_slot(&gb.a[2]);
  struct B t = gb;
}
