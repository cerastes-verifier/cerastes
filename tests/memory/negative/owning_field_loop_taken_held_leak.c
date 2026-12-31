// expect: error leak @ L48
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_held.c
// Pins: 0087 item 4: `v` is replaced while the block held across a back edge is still its member
// Pre-registered from record 0087 item 4: leak at the loop body's closing brace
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_INVARIANT(v == NULL || i != 0 || v->data == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL && i == 0) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
    }
    if (v != NULL && i == 1 && v->data != NULL) {
      *v->data = 2;
    }
    if (v != NULL && i == 2) {
      free(v->data);
      v->data = NULL;
    }
    if (i == 1) {
      free(v);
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

int main(void)
{
  (void)f();
  return 0;
}
