// expect: error check @ L38
// mode: c++20
// twin: tests/memory/static_local_ext_pure_constant_local.cpp
// Pins: the same program with a false `check` on the value of the applied `pure` function: `applied(1)` is 6, not 7
// Written for record 0076 item 8 (question 834): the variables such a body may name (edg-backend-g)
#include <cerastes.h>

static constexpr int step = 2;
const int base = 3;

CERASTES_PURE int applied(int x)
    CERASTES_REQUIRES(x >= 0 && x <= 10)
    CERASTES_ENSURES(r, r == x + 5)
{
  return x + step + base;
}

CERASTES_PURE int unread(int x)
{
  const int k = step;
  int a[2] = {x, k};
  int total = 0;
  for (int v : a)
  {
    int w = v;
    total += w + base;
  }
  return total;
}

CERASTES_PURE const int* where()
{
  return &base;
}

int main()
{
  CERASTES_CHECK(applied(1) == 7);  // <- here
  return 0;
}
