#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  struct hdr *v CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (v == NULL) {
    free(w->x);
    free(w);
    return 0;
  }
  w->n = 1;
  v->n = 1;
  struct hdr **pw = &w;
  struct hdr **pv = &v;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int *r = (int *)malloc(sizeof(int));
  if (r != NULL) {
    *r = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || v == NULL || v->n == 0 || q == NULL || cerastes_owns_block(q))
  CERASTES_INVARIANT(v == NULL || v->n == 0 || w == NULL || w->n == 0 || r == NULL || cerastes_owns_block(r))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(r);
  (void)pw;
  (void)pv;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  if (v != NULL) {
    free(v->x);
    free(v);
  }
  return 0;
}
