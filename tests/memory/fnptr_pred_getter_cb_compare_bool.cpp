// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0076 item 24: a `bool` getter `h->cb == f` (C++ only: in C a comparison is an `int`, which a `bool` getter's value does not read, record 0069 item 8)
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

CERASTES_PURE bool holds_inc(struct holder *h)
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
  h->cb = inc;
  CERASTES_FOLD(holder(h));
}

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
