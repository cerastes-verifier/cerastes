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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL && v->data == NULL) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
    }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (v != NULL) {
        free(v->data);
        if (j == 1) {
          v->data = NULL;
        }
      }
      j = j + 1;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  (void)pv;
  return 0;
}
