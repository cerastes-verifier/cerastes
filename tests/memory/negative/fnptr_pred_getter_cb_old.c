// expect: error postcondition @ L76
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb.c
// Pins: record 0076 item 24: the callback is set between the entry and the return, so it is not the one of before
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct holder {
  fn_t *cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

CERASTES_PURE fn_t *holder_cb(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(holder(h), h->cb);
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct holder *create(fn_t *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, holder(r) && holder_cb(r) == f)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = f;
  CERASTES_FOLD(holder(h));
  return h;
}

void dispose(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  free(h);
}

void set(struct holder *h, fn_t *cb)
    CERASTES_REQUIRES(holder(h) && cb != NULL)
    CERASTES_ENSURES(holder(h) && holder_cb(h) == cb)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = cb;
  CERASTES_FOLD(holder(h));
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
  h->cb = inc;
  CERASTES_FOLD(holder(h));
  return r;  // <- here
}

int run_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h) && holder_cb(h) == inc)
    CERASTES_ENSURES(r, holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  return run(h, 1);
}

int main(void)
{
  struct holder *a = create(inc);
  struct holder *b = create(dec);
  CERASTES_CHECK(holder_cb(a) == inc && holder_cb(b) != inc);
  int r = run_inc(a);
  r = run(b, r);
  CERASTES_CHECK(holder_cb(b) == dec);
  set(b, inc);
  CERASTES_CHECK(holder_cb(b) == holder_cb(a));
  dispose(a);
  dispose(b);
  return r > INT_MIN ? 0 : 1;
}
