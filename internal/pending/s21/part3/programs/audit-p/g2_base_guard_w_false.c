#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct hdr { int *x CERASTES_OWNING; int n; };
int f(void)
{
  struct buf *u = (struct buf *)calloc(1, sizeof(struct buf));
  if (u == NULL) {
    return 0;
  }
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    free(u);
    return 0;
  }
  w->n = 1;
  struct hdr **pw = &w;
  int x = 0;
  int *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns_block(u))
  CERASTES_INVARIANT(w == NULL || w->n == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (*pw != NULL) {
      x = x + 0;
    }
    i = i + 1;
  }
  free(u);
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
