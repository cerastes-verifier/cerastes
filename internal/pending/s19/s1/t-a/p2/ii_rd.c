#include <cerastes.h>
void init(int *k)
    CERASTES_REQUIRES(cerastes_owns(*k))
    CERASTES_ENSURES(cerastes_owns(*k));
void h(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(n >= 0 && cerastes_reads_range(a, n));
void f(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(n >= 0 && cerastes_reads_range(a, n))
{
  int k = 0;
  init(&k);
  h(a, n);
  k = 1;
}
