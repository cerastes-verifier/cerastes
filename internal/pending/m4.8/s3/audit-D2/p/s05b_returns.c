#include <cerastes.h>
int b_assigned_after(const int *p, int n) CERASTES_REQUIRES(0 <= n && n <= 5 && cerastes_reads(*p))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 2) { return *p; } i = i + 1; }
  p = 0;
  return p == 0;
}
int c_assigned_before(const int *p, int n) CERASTES_REQUIRES(0 <= n && n <= 5 && cerastes_reads_range(p, 2))
{
  int i = 0;
  p = p + 1;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 2) { return *p; } i = i + 1; }
  return 0;
}
