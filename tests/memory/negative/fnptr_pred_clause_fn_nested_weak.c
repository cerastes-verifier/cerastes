// expect: error function-type:postcondition @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_nested.c
// Pins: record 0076 item 24: the function that only the nested predicate's clause names does not satisfy the type
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r > x);

struct inner {
  step_fn *cb;
};

struct outer {
  struct inner *in;
  int k;
};

int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r >= x)
{
  return x + 1;
}

// no contract, `fold` or `unfold` names `inner`: it is read for `outer`'s body only
CERASTES_PREDICATE bool inner(struct inner *i)
{
  return cerastes_owns_block(i) && i->cb == step;  // <- here
}

CERASTES_PREDICATE bool outer(struct outer *o)
{
  return cerastes_owns_block(o) && inner(o->in);
}

int run(struct outer *o)
    CERASTES_REQUIRES(outer(o))
    CERASTES_ENSURES(r, outer(o))
{
  CERASTES_UNFOLD(outer(o));
  int k = o->k;
  CERASTES_FOLD(outer(o));
  return k;
}
