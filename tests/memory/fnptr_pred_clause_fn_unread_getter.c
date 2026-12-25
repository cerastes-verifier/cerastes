// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the twins are the rejected tests negative/fnptr_pred_clause_fn_unread_*.c: a body that nothing applies has no row to fail
// Pins: record 0076 item 24: a comparing getter that nothing applies passes the scan
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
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

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}

CERASTES_PURE bool holds_inc(struct holder *h)
{
  return cerastes_unfolding(holder(h), h->cb == inc);
}
