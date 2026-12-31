// expect: error invalid-free @ L37
// expect: error leak @ L41
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_do.c
// Pins: 0087 item 4: a double free at the exit of a `do` loop
// Pre-registered from record 0087 item 4: invalid-free at the second free; leak at the `return` (the refused `do` exit, owning_field_loop_taken_do_false_alarm.c)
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
