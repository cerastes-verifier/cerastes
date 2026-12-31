#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  v->n = 3;
  CERASTES_INVARIANT(v == NULL || v->n >= 0)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(v == NULL ? 0 : v->n)
  while (v != NULL && v->n > 0) {
    int k = v->n;
    free(v->data);
    free(v);
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = NULL;
      v->n = k - 1;
    }
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
