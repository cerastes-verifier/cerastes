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

int fill(struct box *b, int *a, int c)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(a, 4) && 0 <= c && c < 100)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns_range(a, 4) && (c == 0 || r >= 0))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns_block(b) && cerastes_owns_range(a, 4) && 0 <= i && i <= 4 && (c > 0 ? cerastes_forall(nonneg, a, i) : true))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    b->k = i;
    a[i] = (c == 7 && i == 2) ? -1 : i;
    i = i + 1;
  }
  return c == 0 ? 0 : a[2];
}

int main(void)
{
  struct box *b = (struct box *)calloc(1, sizeof(struct box));
  if (b == NULL) {
    return 0;
  }
  int a[4] = {0, 0, 0, 0};
  int v = fill(b, a, 7);
  free(b);
  return 1 / (v >= 0) - 1;
}
