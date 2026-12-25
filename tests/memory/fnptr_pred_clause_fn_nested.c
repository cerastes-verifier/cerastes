// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: a predicate named only as a nested instance: its clause's conversion is read before the dispatchers are written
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
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

// no contract, `fold` or `unfold` names `inner`: it is read for `outer`'s body only
CERASTES_PREDICATE bool inner(struct inner *i)
{
  return cerastes_owns_block(i) && i->cb == step;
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
