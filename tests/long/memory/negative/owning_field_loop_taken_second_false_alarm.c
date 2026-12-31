// expect: error invalid-free @ L40
// expect: error invalid-free @ L40
// expect: error uninitialized @ L40
// expect: error invalid-free @ L40
// expect: error invalid-free @ L41
// expect: error leak @ L56
// expect: error invalid-free @ L59
// expect: error invalid-free @ L59
// expect: error uninitialized @ L59
// expect: error invalid-free @ L59
// expect: error invalid-free @ L60
// timeout: 1200
// mode: c23, c++20
// twin: tests/long/memory/owning_field_loop_taken_second.c
// Pins: 0087 item 4 (a right program that stays refused): the user's site takes the place of the automatic closure for every `owning` member of `v`'s pointee, so `aux`, which no clause names, is not held by the loop.
// What to do instead: name `aux` in a clause of its own (owning_field_loop_taken_second.c).
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
  int *aux CERASTES_OWNING;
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
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      free(v->aux);
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
      v->aux = (int *)malloc(sizeof(int));
      if (v->aux != NULL) {
        *v->aux = 1;
      }
      v->n = i;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v->aux);
    free(v);
  }
  return 0;
}
