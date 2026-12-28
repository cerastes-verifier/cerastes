#include <cerastes.h>
#include <stddef.h>

static const int T[2] = {1, 3};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int lend(const int *q, int i)
    CERASTES_REQUIRES(cerastes_reads(*q) && 0 <= i && i < 2)
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == T[i])
{
  int a = get(q);
  keep(q);
  int b = get(&T[i]);
  return b + (a - a);
}
