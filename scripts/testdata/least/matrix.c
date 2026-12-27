#include <cerastes.h>
#include <stddef.h>

int peek_mats(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][0][0])
{
  (void)n;
  return a[0][0][0];
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1)
{
  keep_slot(&a[1][1][2]);
  keep_slot(&a[1][1][2]);
  peek_mats(a, n);
}
