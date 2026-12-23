// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_call.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): a getter may not read a function-pointer member (record 0076 'Not built': a function-pointer in a getter; record 0070 item 8's pointer-leaf rule) (three reports, one per place the walk meets the member)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
  int k;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int call_inc(void)
{
  return inc(0);
}

CERASTES_PURE int has_callback(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb != NULL ? 1 : 0);  // <- here
}
