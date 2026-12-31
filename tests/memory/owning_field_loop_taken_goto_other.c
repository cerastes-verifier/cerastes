// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 4: the same with another address-taken variable `z` written by name in the loop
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
  if (*pv == NULL) {
    return 0;
  }
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(0 <= z && z <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z = i;
    if (v != NULL && i == 1) {
      free(v->data);
      free(v);
      goto out;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
out:
  CERASTES_CHECK(*pz <= 3);
  if (*pz > 3) {
    return 0;
  }
  return 0;
}

int main(void)
{
  (void)f();
  return 0;
}
