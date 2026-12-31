#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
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
  struct buf **pw = &w;
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_INVARIANT(w == NULL || w->data == NULL || cerastes_owns_block(w->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
      v->n = i;
    }
    if (w != NULL) {
      free(w->data);
      free(w->data);
      free(w);
    }
    *pw = (struct buf *)malloc(sizeof(struct buf));
    if (w != NULL) {
      w->data = (int *)malloc(sizeof(int));
      if (w->data != NULL) {
        *w->data = 1;
      }
      w->n = i;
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
