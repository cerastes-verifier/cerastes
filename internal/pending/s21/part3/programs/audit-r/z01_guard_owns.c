#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int f(void)
{
  struct hdr *u = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (u == NULL) {
    return 0;
  }
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    free(u);
    return 0;
  }
  *q = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns_block(u))
  CERASTES_INVARIANT(u->n == 1 || cerastes_owns(*q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(u->x);
  free(u);
  return 0;
}
