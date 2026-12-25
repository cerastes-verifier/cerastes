// expect: error function-type:permission @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn.c
// Pins: record 0076 item 24: the named function's own contract applies the predicate that names it: it is read after the predicate's body, and a plain function type gives no instance
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder;
CERASTES_PREDICATE bool holder(struct holder *h);

struct holder {
  int (*cb)(struct holder *);
  int n;
};

int count(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h));

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == count;  // <- here
}

int count(struct holder *h)
{
  CERASTES_UNFOLD(holder(h));
  h->n = 1;
  CERASTES_FOLD(holder(h));
  return 0;
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int (*f)(struct holder *) = h->cb;
  CERASTES_FOLD(holder(h));
  return f(h);
}
