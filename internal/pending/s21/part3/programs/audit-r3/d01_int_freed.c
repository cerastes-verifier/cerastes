#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  struct hdr **pw = &w;
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(w->x);
    free(w);
    return 0;
  }
  int *k = (int *)malloc(sizeof(int));
  if (k != NULL) {
    *k = 5;
  }
  t->peek = k;
  free(k);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w != NULL)
  CERASTES_INVARIANT(w == NULL || w->n == 0)
  CERASTES_INVARIANT(w == NULL || w->n != 0 || cerastes_owns_block(t))
  CERASTES_INVARIANT(t->peek == NULL || cerastes_owns_block(t->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(t->x);
  free(t);
  (void)pw;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
