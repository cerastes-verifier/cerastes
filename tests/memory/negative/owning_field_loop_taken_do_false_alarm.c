// expect: error leak @ L39
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_do.c
// Pins: 0087 item 4 (a right program that stays refused): a `do` loop that frees `v` in its last iteration: the closure that the loop carried is claimed after the exit (`leak`); the base says the same for this loop without the clause.
// What to do instead: free `v` after the loop (owning_field_loop_taken_do.c).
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  do {
    i = i + 1;
    if (v != NULL && i == 3) {
      free(v->data);
      free(v);
    }
  } while (i < 3);
  return 0;
}

int main(void)
{
  (void)f();
  return 0;
}
