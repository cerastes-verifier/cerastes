#include <cerastes.h>
#include <stdlib.h>
struct arr { int a[3]; int k; };
struct buf { struct arr *data CERASTES_OWNING; int n; };
struct buf *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct buf *p = (struct buf *)malloc(sizeof(struct buf));
  if (p != NULL) {
    p->data = NULL;
    p->n = 0;
  }
  return p;
}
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
    if (v != NULL) {
      free(v->data);
      free(v);
    }
    *pv = make();
    if (v != NULL && v->data == NULL) {
      struct arr *d = (struct arr *)malloc(sizeof(struct arr));
      if (d != NULL) {
        d->a[0] = 1;
        d->a[1] = 1;
        d->a[2] = 1;
        d->k = 1;
      }
      v->data = d;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
