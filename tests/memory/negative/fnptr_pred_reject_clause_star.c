// expect: rejected cerastes-predicate @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_forms.c
// Pins: record 0076 item 9 (D2): `(*h).cb != NULL` is another node than `h->cb != NULL` and is refused
// Pre-registered from record 0076 item 9 (and its D2, D5) before the run of M4.7 session 4; checked against it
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
  return cerastes_owns_block(h) && (*h).cb != NULL;
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return inc(0);
}
