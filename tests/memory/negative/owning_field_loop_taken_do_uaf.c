// expect: error lifetime @ L44
// expect: error leak @ L52
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_do.c
// Pins: 0087 item 4: `v` is freed at the exit of a `do` loop and tested again after it
// Pre-registered from record 0087 item 4: lifetime at the test of the freed pointer; leak at the closing brace (the refused `do` exit)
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
  do {
    z = i;
    i = i + 1;
    if (v != NULL && i == 3) {
      free(v->data);
      free(v);
    }
  } while (i < 3);
  if (v != NULL) {
    free(v);
  }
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
