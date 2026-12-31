// expect: error uninitialized @ L40
// expect: error check @ L41
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_replace.c
// Pins: 0087 item 4: after the loop `v->n` is not the value of the entry: a place framed under the live guard keeps no value of the block the loop started with
// Pre-registered from record 0087 item 4: uninitialized at the read and check at the check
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
  CERASTES_INVARIANT(v == NULL || i != 0 || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL && i == 0) {
      free(v->data);
    }
    if (v != NULL) {
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->n = i;
    }
    i = i + 1;
  }
  if (v != NULL) {
    int c = v->n;
    CERASTES_CHECK(c == 0);
    v->n = c;
    free(v);
  }
  return 0;
}
