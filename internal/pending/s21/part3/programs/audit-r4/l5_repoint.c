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
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    free(w->x);
    free(w);
    return 0;
  }
  *q = 1;
  int *r = (int *)malloc(sizeof(int));
  if (r == NULL) {
    free(q);
    free(w->x);
    free(w);
    return 0;
  }
  *r = 1;
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(r);
    free(q);
    free(w->x);
    free(w);
    return 0;
  }
  t->peek = r;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0)
  CERASTES_INVARIANT(cerastes_owns_block(t))
  CERASTES_INVARIANT(w == NULL || w->n != 0 || cerastes_owns_block(q))
  CERASTES_INVARIANT(t->peek == NULL || cerastes_owns_block(t->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      t->peek = q;
    }
    i = i + 1;
  }
  free(q);
  free(t->x);
  free(t);
  free(r);
  (void)pw;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
