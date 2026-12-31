#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int *b CERASTES_OWNING;
};

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_INVARIANT(v == NULL || v->b == NULL || cerastes_owns_block(v->b))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      free(v->b);
      v->b = NULL;
      v->data = (int *)malloc(sizeof(int));
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v->b);
    free(v);
  }
  return 0;
}
