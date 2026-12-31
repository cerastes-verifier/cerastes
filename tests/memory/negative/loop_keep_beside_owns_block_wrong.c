// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/loop_keep_beside_owns_block.c
// Pins: the kept value of `t.a` is the one written before the loop
// Pre-registered (M4.8) for the joined tree, before its first run there; program and line corrected once after that run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  long n;
};

struct pair {
  int a;
  int b;
};

int main(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  v->n = 7;
  [[maybe_unused]] struct pair t = {5, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.b = i;
    i = i + 1;
  }
  CERASTES_CHECK(t.a == 6 && v->n == 7);  // <- here
  free(v->data);
  free(v);
  return 0;
}
