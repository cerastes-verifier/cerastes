// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the twins are the rejected tests negative/fnptr_pred_clause_fn_unread_*.c: a predicate that nothing applies has no row to fail
// Pins: record 0076 item 24: a predicate that nothing applies compares its member with a function: the scan of unread bodies lets the designator pass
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
