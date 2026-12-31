#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; int *aux CERASTES_OWNING; };
int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  int i = 0;
  v->aux = (int *)malloc(sizeof(int));
  free(v->aux);
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*pv == NULL || (*pv)->aux == NULL || cerastes_owns_block((*pv)->aux))
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  (void)pv;
  return 0;
}
