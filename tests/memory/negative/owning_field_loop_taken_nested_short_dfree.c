// expect: error invalid-free @ L40
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_nested_short.c
// Pins: 0087 item 4: a double free in the inner of two loops (short form of owning_field_loop_taken_nested_dfree.c)
// Pre-registered from record 0087 item 4: invalid-free at the second free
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
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 2)
    CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
    CERASTES_DECREASES(2 - i)
    while (i < 2) {
      if (v != NULL && v->data != NULL) {
        free(v->data);
        free(v->data);
        v->data = NULL;
      }
      i = i + 1;
    }
    k = k + 1;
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
