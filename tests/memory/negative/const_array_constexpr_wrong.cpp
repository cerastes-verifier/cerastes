// expect: error check @ L24
// mode: c++20
// twin: tests/memory/const_array_constexpr.cpp
// Pins: K[1] of the constexpr array is 2: claimed 3 fails the check
// Pre-registered from record 0075 item 11 (a) (D2) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
constexpr int K[3] = {1, 2, 3};
constexpr int N = K[2];
static_assert(K[2] == 3, "folded");

int get(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  return K[i];
}

int main()
{
  int a[K[1]] = {5, 6};
  int b[N] = {1, 2, 3};
  int v = get(1);
  CERASTES_CHECK(K[1] == 3);  // <- here
  (void)v;
  return a[0] - 5 + b[0] - 1;
}
