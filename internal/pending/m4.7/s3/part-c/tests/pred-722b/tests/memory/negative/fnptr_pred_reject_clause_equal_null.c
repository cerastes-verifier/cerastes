// expect: rejected cerastes-predicate @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_call.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): `== NULL` is no clause (only `!= NULL` is read): the predicate is refused (UNSURE: the line and tag, record 0070 item 1's one `predicate` diagnostic)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)  // <- here
{
  return cerastes_owns_block(h) && h->cb == NULL;
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return inc(0);
}
