// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 5 (S15): a function pointer member of a `constexpr` structure of static storage used as a value or called (an initializer, an assignment, an argument, a `return`, a comparison, a call), which the front end folds, is the block's value, with its type's contract
#include <cerastes.h>
#include <stddef.h>

typedef int up_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1);

static int inc(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

struct ops {
  up_fn *up;
  up_fn *none;
};

static constexpr struct ops T = {inc, nullptr};

static int app(up_fn *g)
{
  (void)g;
  return 0;
}

static up_fn *get(void)
    CERASTES_ENSURES(r, r == inc)
{
  return T.up;
}

int main(void)
{
  up_fn *a = T.up;
  up_fn *b = nullptr;
  b = T.up;
  constexpr up_fn *c = T.up;
  CERASTES_CHECK(a == inc && b == inc && c == inc);
  up_fn *h = get();
  CERASTES_CHECK(h == inc);
  int v = T.up == inc;
  int n = T.none != nullptr;
  int r = T.up(1);
  CERASTES_CHECK(v == 1 && n == 0 && r == 2);
  int used = (a == inc) + (b == inc) + (c == inc) + (h == inc);
  return app(T.up) + (v - 1) + n + (r - 2) + (used - used);
}
