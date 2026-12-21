#include <cerastes.h>
#include <stddef.h>
static const int K[2] = {1, 2};
int get(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) { return *p; }
int f(int *p, int n, int j) CERASTES_REQUIRES(0 <= j && j < 2 && 0 <= n && n < 100 && cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p))
{
  int c = K[j];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = get(p);
    i++;
  }
  return c;
}
