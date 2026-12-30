#include <cerastes.h>
void g(int *p, int *a, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*p) && n >= 0 && cerastes_reads_range(a, n));
void f(int *p, int *a, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*p) && n >= 0 && cerastes_reads_range(a, n))
{
  g(p, a, n);
}
