#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct box {
  int a[4];
  int k;
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int *pick(int *a, int c)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && 0 <= c && c < 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, 4) && r == a + c && a <= r && (c == 0 || cerastes_forall(nonneg, a, 4)))
{
  a[0] = 0;
  a[1] = 1;
  a[2] = 2;
  a[3] = c == 0 ? -1 : 3;
  return a + c;
}

int main(void)
{
  int a[4] = {0, 0, 0, 0};
  int *p = pick(a, 3);
  return 1 / (*p >= 0) - 1;
}
