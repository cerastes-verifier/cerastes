#include <cerastes.h>
void g(int *a, int n, int *k)
    CERASTES_REQUIRES(cerastes_owns(*k) && n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*k) && n >= 0 && cerastes_reads_range(a, n));
void f(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(n >= 0 && cerastes_reads_range(a, n))
{
  int k = 0;
  g(a, n + 1, &k);
  k = 1;
}
