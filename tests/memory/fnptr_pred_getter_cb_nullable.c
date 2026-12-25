// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: a getter over a nullable predicate, `p == NULL ? NULL : p->cb`: null for no object and for a `calloc`ed one, the function after a set
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct holder {
  fn_t *cb;
  fn_t *spare;
};

CERASTES_PREDICATE bool slot(struct holder *h)
{
  return h == NULL || (cerastes_owns_block(h) && h->spare == NULL);
}

CERASTES_PURE fn_t *slot_cb(struct holder *h)
    CERASTES_REQUIRES(slot(h))
{
  return cerastes_unfolding(slot(h), h == NULL ? NULL : h->cb);
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void slot_set(struct holder *h, fn_t *f)
    CERASTES_REQUIRES(slot(h) && h != NULL)
    CERASTES_ENSURES(slot(h) && slot_cb(h) == f)
{
  CERASTES_UNFOLD(slot(h));
  h->cb = f;
  CERASTES_FOLD(slot(h));
}

int main(void)
{
  [[maybe_unused]] struct holder *none = NULL;
  CERASTES_FOLD(slot(none));
  CERASTES_CHECK(slot_cb(none) == NULL);
  CERASTES_UNFOLD(slot(none));
  struct holder *h = (struct holder *)calloc(1, sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  CERASTES_FOLD(slot(h));
  CERASTES_CHECK(slot_cb(h) == NULL);
  slot_set(h, inc);
  CERASTES_CHECK(slot_cb(h) == &inc);
  CERASTES_UNFOLD(slot(h));
  free(h);
  return 0;
}
