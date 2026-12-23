// expect: error fold @ L42
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_bodiless.c
// Pins: record 0076 item 9 (D3): in a file with a function without a body, the clause is still owed at `fold`
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*cb)(int);
};

CERASTES_PREDICATE bool boxed(struct ops *s)
{
  return cerastes_owns_block(s) && s->cb != NULL;
}

void fire(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s));

static int handler(int x)
{
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->cb = NULL;
  free(o);
  return x;
}

int use(struct ops *b)
    CERASTES_REQUIRES(boxed(b))
    CERASTES_ENSURES(r, boxed(b))
{
  CERASTES_UNFOLD(boxed(b));
  b->cb = handler;
  b->cb = NULL;
  CERASTES_FOLD(boxed(b));  // <- here
  return 0;
}

void pass(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  fire(s);
}
