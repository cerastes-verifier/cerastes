#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  w->peek = (int *)malloc(sizeof(int));
  struct hdr **pw = &w;
  if (w->peek != NULL) {
    *w->peek = 1;
  }
  int *z = w->peek;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0)
  CERASTES_INVARIANT(*pw == NULL || (*pw)->peek == NULL || cerastes_owns_block((*pw)->peek))
  CERASTES_INVARIANT(z == NULL || cerastes_owns_block(z))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  (void)pw;
  free(z);
  return 0;
}
