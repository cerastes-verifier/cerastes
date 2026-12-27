#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int peek_s(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].x)
{
  (void)n;
  return p[0].x;
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  keep_slot(&p[1].y);
  keep_slot(&p[1].y);
  peek_s(p, n);
}
