// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_header.c
// Pins: record 0076 item 24: the header's clause gives the identity, so the contrary `check` fails
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
#include "../headers/fnptr_pred_clause.h"

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_CHECK(h->cb != inc);  // <- here
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}
