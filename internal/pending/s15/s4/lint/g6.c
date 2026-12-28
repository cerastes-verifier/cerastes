#include <cerastes.h>
static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static int grd(const int *p, int n)
    CERASTES_REQUIRES(p == 0 || (0 <= n && cerastes_reads_range(p, n)))
    CERASTES_ENSURES(r, (p == 0 || cerastes_reads_range(p, n)) && r == 2)
{
  (void)p; (void)n;
  return K[1];
}
int main(void)
{
  int f = grd(M, 2);
  return f - 2;
}
