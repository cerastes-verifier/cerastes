// expect: error leak @ L37
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_for.c
// Pins: 0087 item 4: a `for` loop that frees `v` without `v->data`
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; ++i) {
    if (v != NULL) {
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
      v->n = i;
    }
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
