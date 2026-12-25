// expect: error postcondition @ L51
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_compare.c
// Pins: record 0076 item 24: another function is stored than the one the comparing getter names
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct holder {
  fn_t *cb;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE int holds_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb == inc);
}

CERASTES_PURE int has_cb(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb != NULL ? 1 : 0);
}

void set_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h) && holds_inc(h) && has_cb(h) == 1)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = dec;
  CERASTES_FOLD(holder(h));
}  // <- here

void clear(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h) && !holds_inc(h) && has_cb(h) == 0)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = NULL;
  CERASTES_FOLD(holder(h));
}

int main(void)
{
  struct holder *h = (struct holder *)calloc(1, sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  CERASTES_FOLD(holder(h));
  CERASTES_CHECK(!holds_inc(h) && has_cb(h) == 0);
  set_inc(h);
  clear(h);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return dec(1);
}
