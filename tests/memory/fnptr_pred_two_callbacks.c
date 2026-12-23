// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: one value clause per callback: `fold` owes both, `unfold` gives both
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*open)(int);
  int (*close)(int);
};

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return cerastes_owns_block(o) && o->open != NULL && o->close != NULL;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops *create(void)
    CERASTES_ENSURES(r, ops(r))
{
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->open = inc;
  o->close = inc;
  CERASTES_FOLD(ops(o));
  return o;
}

int run(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  CERASTES_UNFOLD(ops(o));
  int a = o->open(x);
  int b = o->close(a);
  CERASTES_FOLD(ops(o));
  return b;
}
