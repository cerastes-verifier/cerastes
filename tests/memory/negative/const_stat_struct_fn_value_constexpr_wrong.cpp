// expect: error precondition @ L49
// mode: c++20
// twin: tests/memory/const_stat_struct_fn_value_constexpr.cpp
// Pins: the call through the member checks the contract of its type: `up_fn` requires `x < 100`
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
  int r = T.up(100);  // <- here
  CERASTES_CHECK(v == 1 && n == 0 && r == 101);
  int used = (a == inc) + (b == inc) + (c == inc) + (h == inc);
  return app(T.up) + (v - 1) + n + (r - 101) + (used - used);
}
