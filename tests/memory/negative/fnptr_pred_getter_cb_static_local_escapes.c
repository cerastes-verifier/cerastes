// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_static_local.c
// Pins: record 0076 item 24: a function converted only in a getter is escaped: a foreign call may call it, so its `static` local may change
// Written after Part Q's code, from Audit Q3 (should fix 3), and run on it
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
  return cerastes_owns_block(h);
}

int plain(int x)
{
  return x;
}

int elsewhere(void)
    CERASTES_ENSURES(r, r >= 0);

static int counted(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  static int n = 0;
  (void)x;
  [[maybe_unused]] int before = n;
  int r = elsewhere();
  CERASTES_CHECK(n == before);  // <- here
  if (n < 5) {
    ++n;
  }
  return r;
}

[[maybe_unused]] CERASTES_PURE static int holds_it(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb == counted);
}

int main(void)
{
  return counted(1) < 0;
}
