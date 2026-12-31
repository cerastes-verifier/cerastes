#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  w->n = 1;
  struct hdr **pw = &w;
  int x = 0;
  int *q = &x;
  int k = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(0 <= k && k <= i)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (*pw != NULL) {
      k = k + 1;
    }
    i = i + 1;
  }
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  (void)pw;
  k = *q;
  return 0;
}
