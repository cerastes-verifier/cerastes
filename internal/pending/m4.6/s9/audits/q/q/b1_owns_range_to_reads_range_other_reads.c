#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

int first(const int *a, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return a[0];
}

int f(int *p, int n, const int *q, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && n > 0 && cerastes_owns_range(p, n) && cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_reads(*q))
{
  int c = K[i];
  (void)c;
  return first(p, n);
}

int main(void)
{
  return 0;
}
