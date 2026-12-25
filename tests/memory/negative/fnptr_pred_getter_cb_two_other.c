// expect: error postcondition @ L68
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_two.c
// Pins: record 0076 item 24: the copy stores another function than the source's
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

void copy(struct holder *from, struct holder *to)
    CERASTES_REQUIRES(holder(from) && holder(to))
    CERASTES_ENSURES(holder(from) && holder(to) && holder_cb(to) == holder_cb(from) && holder_cb(from) == cerastes_old_value(holder_cb(from)))
{
  CERASTES_UNFOLD(holder(from));
  CERASTES_UNFOLD(holder(to));
  to->cb = dec;
  CERASTES_FOLD(holder(from));
  CERASTES_FOLD(holder(to));
}  // <- here

int main(void)
{
  struct holder *a = create(inc);
  struct holder *b = create(dec);
  copy(a, b);
  CERASTES_CHECK(holder_cb(b) == inc);
  dispose(a);
  dispose(b);
  return 0;
}
