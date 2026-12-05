// expect: rejected cerastes-predicate @ L17
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M8: a block atom on a structure with a structure member): tag `predicate` at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a block atom on a structure with a structure member
#include <cerastes.h>

struct inner {
  int x;
};

struct outer {
  struct inner in;
  int y;
};

CERASTES_PREDICATE bool outer(struct outer *o)  // <- here
{
  return cerastes_owns_block(o);
}

void use(struct outer *o)
    CERASTES_REQUIRES(outer(o))
{
  (void)o;
}
