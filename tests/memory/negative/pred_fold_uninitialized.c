// expect: error uninitialized @ L25
// mode: c23, c++20
// twin: tests/memory/pred_fold_unfold_local.c
// Pins: 0069 item 6: the flags row of `fold` (message: folds `cell(c)` while `c->x` has no value)
// Pre-registered from record 0069 item 6, before any run; one error: `uninitialized` at the `fold` (the block is fresh from malloc and `c->x` has no value); the result's instance is returned, so the ensures holds
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *make(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  CERASTES_FOLD(cell(c));  // <- here
  return c;
}
