// expect: error postcondition @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_compare_seq.c
// Pins: record 0076 item 24: the element is 0 where another value is stored than the function the getter names
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct holder {
  fn_t *cb;
  int k;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE cerastes_seq(int) vals(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), cerastes_seq_of(int, h->cb == inc ? 1 : 0, h->k));
}

void set_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h) && cerastes_seq_len(vals(h)) == 2 && cerastes_seq_at(vals(h), 0) == 1)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = NULL;
  CERASTES_FOLD(holder(h));
}  // <- here
