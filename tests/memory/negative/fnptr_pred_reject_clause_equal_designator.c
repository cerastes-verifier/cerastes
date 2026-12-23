// expect: rejected cerastes-predicate @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_forms.c
// Pins: record 0076 item 9 (question 743): a comparison with a function's name is no value clause (it would be a conversion site in a predicate)
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
  int (*other)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)  // <- here
{
  return cerastes_owns_block(h) && h->cb == inc;
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return inc(0);
}
