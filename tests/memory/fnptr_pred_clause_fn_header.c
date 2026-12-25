// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: the predicate and its clause `== f` stand in a header of the program
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
#include "headers/fnptr_pred_clause.h"

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_CHECK(h->cb == inc);
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}
