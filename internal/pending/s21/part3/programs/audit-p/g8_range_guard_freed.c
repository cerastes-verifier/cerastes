#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
int f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2))
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  int i = 0;
  v->data = (int *)malloc(sizeof(int));
  free(v->data);
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (v != NULL) {
    free(v);
  }
  (void)pv;
  return 0;
}
