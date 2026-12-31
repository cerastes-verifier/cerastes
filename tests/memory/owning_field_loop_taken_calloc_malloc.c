// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 4: the loop replaces a `calloc`ed block by a `malloc`ed one and writes `n` before it reads it: the written site has no fill flag
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(s == 0 || s == 1)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = NULL;
      v->n = i;
    }
    if (v != NULL && v->n == 1) {
      s = 1;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return s;
}

int main(void)
{
  (void)f();
  return 0;
}
