#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  w->peek = q;
  struct hdr **pp = &w;
  struct hdr ***ppp = &pp;
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n >= 0)
  CERASTES_INVARIANT(**ppp == NULL || (**ppp)->peek == NULL || cerastes_owns_block((**ppp)->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  (void)pp;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
