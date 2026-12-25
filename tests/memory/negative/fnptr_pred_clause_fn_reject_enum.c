// expect: rejected cerastes-unsupported_expression @ L24
// mode: c23
// c-only: C's compatible enumeration types
// twin: tests/memory/fnptr_pred_clause_fn.c
// Pins: record 0076 item 24: C's compatible types are not one type: a function that takes an enumeration, named for a member of type `void (*)(unsigned)` (item 4)
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

enum color { RED, GREEN };

void paint(enum color x)
{
}

struct holder {
  void (*cb)(unsigned);
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == paint;  // <- here
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return 0;
}
