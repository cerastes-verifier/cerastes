// expect: verified
// expect: native-ok
// mode: c++20
// Pins: the body of a `pure` function, applied by an annotation or not, names its parameters, its local variables (those of a nested block and of a loop included) and the
// named constants of this file, a constant's address included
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
  CERASTES_CHECK(applied(1) == 6);
  return 0;
}
