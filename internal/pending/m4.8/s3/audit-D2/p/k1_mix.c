#include <cerastes.h>
CERASTES_PURE bool pos(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
CERASTES_PURE int share(const int *a, int n) CERASTES_REQUIRES(1 <= n && cerastes_reads_range(a, n) && cerastes_forall(pos, a, n)) CERASTES_ENSURES(r, 0 <= r && r <= 100) { return 100 / a[0]; }
int k1_ptr_to_local(void) CERASTES_ENSURES(r, r == 5)
{
  int a[3] = {5, 6, 7}; int *p = a; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && p[0] == 5) CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  return p[0];
}
int k4_repeat(const int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(pos, a, 4)) CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && cerastes_forall(pos, a, 4) && r == 100 / a[0])
{ return 100 / a[0]; }
int k5_inv(const int *a, int n) CERASTES_REQUIRES(1 <= n && n < 9 && cerastes_reads_range(a, n) && cerastes_forall(pos, a, n) && a[0] > 1) CERASTES_ENSURES(r, r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(pos, a, n) && a[0] > 1 && share(a, n) >= 0) CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; }
  return 0;
}
