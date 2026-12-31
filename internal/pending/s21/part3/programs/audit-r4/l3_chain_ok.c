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
  struct hdr *o CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (o == NULL) {
    free(r);
    free(q);
    free(w->x);
    free(w);
    return 0;
  }
  o->peek = r;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0)
  CERASTES_INVARIANT(w == NULL || w->n != 0 || cerastes_owns_block(q))
  CERASTES_INVARIANT(o != NULL)
  CERASTES_INVARIANT(cerastes_owns_block(o))
  CERASTES_INVARIANT(o->peek == NULL || cerastes_owns_block(o->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    o->n = i;
    i = i + 1;
  }
  free(q);
  free(o->x);
  free(o);
  free(r);
  (void)pw;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
