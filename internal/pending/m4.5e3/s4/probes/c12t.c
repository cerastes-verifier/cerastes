#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int at(const int *a, int n, int k) CERASTES_REQUIRES(0 <= k && k < n && cerastes_reads_range(a, n)) { return a[k]; }
int c12t(void)
{
  int s[4] = {1, 2, 3, 4};
  int u[4] = {5, 6, 7, 8};
  int *q = s;
  q = u;
  CERASTES_CHECK(at(s, 4, 3) == 4 && at(q, 4, 3) == 8); /* control: verifies */
  CERASTES_CHECK(at(s, 4, 2) == 4); // <- L11 check (it is 3)
  return s[0] + u[0];
}
