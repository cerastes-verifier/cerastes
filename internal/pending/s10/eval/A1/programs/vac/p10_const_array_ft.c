// H30 vacuity probe (gen.py): ft
#include <cerastes.h>
#include <stdlib.h>
int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2))
{
  CERASTES_CHECK(1 == 0);
  return (p[0] > 0) + (p[1] > 0);
}
int main(void)
{
  const int c[2] = {1, 2};
  const int *p = c;
  int r = f(p);
  int r2 = f(c);
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(1 == 1);
  return r > 100;
}
