// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 7 and 9 (D4): the same structure and function without a body, where no implementer calls it: accepted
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
  CERASTES_FOLD(boxed(b));
  return 0;
}

void pass(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  fire(s);
}
