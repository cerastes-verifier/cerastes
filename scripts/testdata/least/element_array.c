#include <cerastes.h>
#include <stddef.h>

struct W {
  int a[3];
  int n;
};

int peek_elem(const struct W *p, int i)
    CERASTES_REQUIRES(cerastes_reads(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_reads(p[i]) && r == p[i].n)
{
  return p[i].n;
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(const struct W *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  keep_slot(&p[1].a[2]);
  keep_slot(&p[1].a[2]);
  peek_elem(p, 1);
}
