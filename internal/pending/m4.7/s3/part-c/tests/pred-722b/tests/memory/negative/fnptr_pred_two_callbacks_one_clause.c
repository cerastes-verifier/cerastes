// expect: error null-dereference @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_two_callbacks.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): a clause gives its own member only
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*open)(int);
  int (*close)(int);
};

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return cerastes_owns_block(o) && o->open != NULL;
}

int run(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  CERASTES_UNFOLD(ops(o));
  int a = o->open(x);
  int b = o->close(a);  // <- here
  CERASTES_FOLD(ops(o));
  return b;
}
