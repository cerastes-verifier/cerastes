#include <cerastes.h>
#include <stdlib.h>

struct leaf {
  int *x CERASTES_OWNING;
  int k;
};

struct buf {
  struct leaf *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  v->data = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      if (v->data != NULL) {
        free(v->data->x);
      }
      free(v->data);
      v->data = (struct leaf *)calloc(1, sizeof(struct leaf));
    }
    i = i + 1;
  }
  if (v != NULL) {
    if (v->data != NULL) {
      free(v->data->x);
    }
    free(v->data);
    free(v);
  }
  return 0;
}
