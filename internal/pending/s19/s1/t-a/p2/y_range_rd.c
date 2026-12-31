#include <cerastes.h>
void g(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(n >= 0 && cerastes_reads_range(a, n));
void f(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(n >= 0 && cerastes_reads_range(a, n))
{
  int k = 0;
  int *q = &k;
  g(a, n);
  *q = 1;
}
