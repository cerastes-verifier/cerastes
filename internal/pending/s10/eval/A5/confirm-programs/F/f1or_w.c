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

void fill(struct box *b, int c)
    CERASTES_REQUIRES(cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(b) && (c == 0 || cerastes_forall(nonneg, b->a, 4)))
{
  (void)c;
  b->k = 1;
  b->a[0] = 0;
  b->a[1] = 1;
  b->a[2] = 2;
  b->a[3] = (c == 7 ? -1 : 3);
}

int main(void)
{
  struct box *b = (struct box *)calloc(1, sizeof(struct box));
  if (b == NULL) {
    return 0;
  }
  fill(b, 7);
  int v = b->a[3];
  free(b);
  return 1 / (v >= 0) - 1;
}
