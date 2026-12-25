// expect: error postcondition @ L65
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_result.c
// Pins: record 0076 item 24: the function returns another function than the one held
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

fn_t *current(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h) && r == holder_cb(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_FOLD(holder(h));
  return dec;  // <- here
}

int main(void)
{
  struct holder *h = create(inc);
  fn_t *f = current(h);
  CERASTES_CHECK(f == inc);
  int r = f(1);
  dispose(h);
  return r > 0 ? 0 : 1;
}
