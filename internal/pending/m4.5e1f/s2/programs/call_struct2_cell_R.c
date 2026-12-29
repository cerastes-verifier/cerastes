#include <cerastes.h>
#include <stddef.h>

struct Q {
  int x;
  int y;
};

int peek_q(const struct Q *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].x)
{
  (void)n;
  return p[0].x;
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(const struct Q *p, const int *x, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads(*x) && n > 2)
{
  int a = p[1].x;
  keep_slot(&p[1].y);
  keep_slot(&p[1].y);
  int r = peek_q(p, n);
  (void)r;
  if (r == *x) {
  }
  CERASTES_CHECK(a == p[1].x);
}
