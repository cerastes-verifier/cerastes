// expect: rejected cerastes-predicate @ L13
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M8: a block atom on a structure with an owning member): tag `predicate` at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a block atom on a structure with an `owning` member
#include <cerastes.h>

struct holder {
  int *p CERASTES_OWNING;
  int k;
};

CERASTES_PREDICATE bool holder(struct holder *h)  // <- here
{
  return cerastes_owns_block(h);
}

void use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  (void)h;
}
