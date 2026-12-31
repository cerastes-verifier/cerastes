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
  struct buf *o CERASTES_OWNING = NULL;
  if (v->n == 0) {
    pv = &o;
  }
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      *pv = (struct buf *)calloc(1, sizeof(struct buf));
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
