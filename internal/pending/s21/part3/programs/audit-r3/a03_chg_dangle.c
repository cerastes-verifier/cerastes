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
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int *r = (int *)malloc(sizeof(int));
  if (r != NULL) {
    *r = 2;
  }
  w->peek = q;
  v->peek = r;
  struct hdr **pw = &w;
  struct hdr **pv = &v;
  free(r);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n >= 0)
  CERASTES_INVARIANT(*pw == NULL || (*pw)->peek == NULL || cerastes_owns_block((*pw)->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      pw = pv;
    }
    i = i + 1;
  }
  (void)pv;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  if (v != NULL) {
    free(v->x);
    free(v);
  }
  free(q);
  return 0;
}
