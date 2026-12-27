#include <cerastes.h>
#include <stddef.h>

int peek_g(const int *p, int n)
    CERASTES_REQUIRES(n == 0 || cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, n == 0 || cerastes_reads_range(p, n))
{
  if (n > 0) {
    return p[0];
  }
  return 0;
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  peek_g(p, n);
}
