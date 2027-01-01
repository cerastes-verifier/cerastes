#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct cb {
  const int lim;
  int a[4];
};

CERASTES_PURE bool below(int i, const int *a, int n, int lim)
{
  return !(0 <= i && i < n) || a[i] <= lim;
}

void fill(struct cb *b, int c)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->lim == 5)
    CERASTES_ENSURES(cerastes_owns(*b) && b->lim == 5 && (c == 0 || cerastes_forall(below, b->a, 4, b->lim)))
{
  b->a[0] = 0;
  b->a[1] = 1;
  b->a[2] = c == 0 ? 6 : 5;
  b->a[3] = 5;
}

int main(void)
{
  struct cb b = {5, {0, 0, 0, 0}};
  fill(&b, 7);
  return 1 / (b.a[2] <= 5) - 1;
}
