#include <cerastes.h>
#include <stddef.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2)
{
  keep_slot(&p[2]);
  keep_slot(&p[2]);
  peek(&p[1], n - 1);
}
