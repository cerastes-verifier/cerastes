#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void keep2(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
{
  (void)p;
  (void)q;
}

int f(const int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  int c = K[i];
  keep2(p, p);
  return c;
}

int main(void)
{
  return 0;
}
