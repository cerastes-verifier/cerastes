#include <cerastes.h>
#include <stdlib.h>
struct pl { int n; int m; };
int f(void)
{
  struct pl *h = (struct pl *)malloc(sizeof(struct pl));
  if (h == NULL) {
    return 0;
  }
  h->n = 0;
  h->m = 0;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns_block(h))
  CERASTES_INVARIANT(h->n == 0 || q == NULL || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(h);
  return 0;
}
