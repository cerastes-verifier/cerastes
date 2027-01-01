#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE int first(const int *p, int n)
    CERASTES_REQUIRES(n <= 0 || cerastes_reads_range(p, n))
{
  return n <= 0 ? 0 : p[0];
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  int b[2] = {1, 1};
  CERASTES_CHECK(first(b, 2) == 1);
  b[0] = 5;
  CERASTES_CHECK(first(b, 2) == 1);
  return b[0];
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
