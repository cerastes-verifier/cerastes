#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(int c)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf *w CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (w == NULL) {
    free(v);
    return 0;
  }
  struct buf **pv = &v;
  if (c) {
    pv = &w;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_INVARIANT(w == NULL || w->data == NULL || cerastes_owns_block(w->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      v->data = NULL;
    }
    if (w != NULL) {
      free(w->data);
      w->data = NULL;
    }
    if (*pv != NULL) {
      free(*pv);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (*pv != NULL) {
      (*pv)->data = (int *)malloc(sizeof(int));
      (*pv)->n = i;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  if (w != NULL) {
    free(w->data);
    free(w);
  }
  return 0;
}
