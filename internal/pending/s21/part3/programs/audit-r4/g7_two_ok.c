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
  struct hdr *v CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  struct hdr **pv = &v;
  int *r = (int *)malloc(sizeof(int));
  if (r != NULL) {
    *r = 1;
  }
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w != NULL) {
    w->x = (int *)malloc(sizeof(int));
    if (w->x != NULL) {
      *w->x = 1;
    }
  }
  if (t != NULL) {
    t->peek = r;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->n == 0)
  CERASTES_INVARIANT(w == NULL || w->x == NULL || cerastes_owns_block(w->x))
  CERASTES_INVARIANT(v == NULL || v->n != 0 || t == NULL || cerastes_owns_block(t))
  CERASTES_INVARIANT(t == NULL || t->peek == NULL || cerastes_owns_block(t->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (t != NULL) {
    free(t->x);
    free(t);
  }
  free(r);
  (void)pv;
  if (v != NULL) {
    free(v->x);
    free(v);
  }
  (void)pw;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
