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

void fill(struct box *b, int *a, int c)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(a, 4))
    CERASTES_ENSURES(cerastes_owns_block(b) && cerastes_owns_range(a, 4) && (cerastes_forall(nonneg, a, 4) || c == 0))
{
  (void)c;
  b->k = 1;
  a[0] = 0;
  a[1] = 1;
  a[2] = 2;
  a[3] = (c == 0 ? -1 : 3);
}

int main(void)
{
  struct box *b = (struct box *)calloc(1, sizeof(struct box));
  if (b == NULL) {
    return 0;
  }
  int a[4] = {0, 0, 0, 0};
  fill(b, a, 7);
  int v = a[3];
  free(b);
  return 1 / (v >= 0) - 1;
}
