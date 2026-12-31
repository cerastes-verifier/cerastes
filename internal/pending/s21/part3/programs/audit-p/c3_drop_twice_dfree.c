#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
void renew(struct buf **p)
    CERASTES_REQUIRES(cerastes_owns(*p) && (*p == NULL || (cerastes_owns_block(*p) && ((*p)->data == NULL || cerastes_owns_block((*p)->data)))))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == NULL)
{
  if (*p != NULL) {
    free((*p)->data);
    free(*p);
    *p = NULL;
  }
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
  CERASTES_INVARIANT(v == NULL || v->n >= 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
    }
    renew(pv);
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
      v->n = 1;
    }
    i = i + 1;
  }
  renew(pv);
  return 0;
}
