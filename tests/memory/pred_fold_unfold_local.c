// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 items 3 and 6: a read predicate over `struct cell`; `fold` takes the block (no liveness row), `unfold` gives it back; `free` after `unfold` finds the token and the whole liveness cell as today
// Pre-registered from record 0069 item 6, before any run; verifies in both modes: a block taken from malloc, written, folded, unfolded, written, folded, unfolded and freed (the rows of fold and unfold hold)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

int main(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 1;
  CERASTES_FOLD(cell(c));
  CERASTES_UNFOLD(cell(c));
  c->x = 2;
  CERASTES_FOLD(cell(c));
  CERASTES_UNFOLD(cell(c));
  free(c);
  return 0;
}
