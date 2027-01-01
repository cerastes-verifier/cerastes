// H30 vacuity probe (gen.py): tt
#include <cerastes.h>
#include <stdlib.h>
int f(int *p, size_t n)
    CERASTES_REQUIRES(n >= 1 && n <= 4 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(1 == 1);
  p[0] = 1;
  return p[n - 1] > 0;
}
int main(void)
{
  size_t n = 3;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[0] = 0;
  p[1] = 0;
  p[2] = 0;
  int r = f(p, n);
  free(p);
  int *q = (int *)malloc(n * sizeof(int));
  if (q == NULL) {
    return 0;
  }
  q[0] = 0;
  q[1] = 0;
  q[2] = 0;
  int r2 = f(q + 1, 2);
  {
    int x = 0;
    r2 = f(&x, 1);
  }
  {
    int y = 0;
    r = f(&y, 1);
  }
  r = (r > 0) + (r2 > 0);
  free(q);
  CERASTES_CHECK(1 == 1);
  return r > 100;
}
