// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: a function that no getter and no other site converts: its `static` local is the same after a foreign call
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
  CERASTES_CHECK(n == before);
  if (n < 5) {
    ++n;
  }
  return r;
}

[[maybe_unused]] CERASTES_PURE static int holds_it(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb == plain);
}

int main(void)
{
  return counted(1) < 0;
}
