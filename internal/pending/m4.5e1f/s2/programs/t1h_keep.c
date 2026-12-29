#include "k.h"
int fz(const int *p, int n, int b)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000)
{
  int a = p[2];
  int s = 0;
  (void)b;
  keep_slot(&p[1]);
  keep_slot(&p[0]);
  keep_slot(&p[2]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && a == p[2]) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i] == 7) { s = 1; }
    i++;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n && a == p[2]) CERASTES_DECREASES(n - j) while (j < n) {
    if (p[j] == 8) { s = 1; }
    j++;
  }
  int m = 0;
  CERASTES_INVARIANT(0 <= m && m <= n && a == p[2]) CERASTES_DECREASES(n - m) while (m < n) {
    if (p[m] == 9) { s = 1; }
    m++;
  }
  CERASTES_CHECK(a != p[2]); // <- false
  return s;
}
