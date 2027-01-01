#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE int second(const int *p, int n)
    CERASTES_REQUIRES(n >= 2 && cerastes_reads_range(p, n))
{
  return p[1];
}
static void fill(int *p, int n)
    CERASTES_REQUIRES(n == 2 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0] = 5;
  p[1] = 5;
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  int b[2] = {1, 1};
  CERASTES_CHECK(second(b, 2) == 1);
  fill(b, 2);
  CERASTES_CHECK(second(b, 2) == 1);
  return b[1];
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
