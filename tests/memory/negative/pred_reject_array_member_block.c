// expect: rejected cerastes-predicate @ L12
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M8: a block atom on a structure with an array member): tag `predicate` at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a block atom on a structure with an array member
#include <cerastes.h>

struct buf {
  int a[4];
};

CERASTES_PREDICATE bool buf(struct buf *b)  // <- here
{
  return cerastes_owns_block(b);
}

void use(struct buf *b)
    CERASTES_REQUIRES(buf(b))
{
  (void)b;
}
