#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int main(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  if (*pv == NULL) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v != NULL && (v->data == NULL || cerastes_owns_block(v->data)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    switch (i) {
    case 1:
      if (v->data == NULL) {
        v->data = (int *)malloc(sizeof(int));
      }
      *pv = v;
      v->data = v->data;
      (*pv)->data = NULL;
      i = i + 1;
      continue;
    default:
      break;
    }
    i = i + 1;
  }
  free(v->data);
  free(v);
  return 0;
}
