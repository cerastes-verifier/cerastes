// expect: verified
// expect: native-ok
// mode: c++20
// Pins: C++ constexpr int arrays: reads fold in constant contexts (rule E: a static_assert, a constant, an array bound) and read memory elsewhere (a variable index in a holder)
// Pre-registered from record 0075 item 11 (a) (a C++ constexpr array is a const one; D2) (Part C2), before any run: verifies (C++20)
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
  CERASTES_CHECK(a[1] == 6 && b[2] == 3);
  CERASTES_CHECK(K[0] == 1 && N == 3);
  CERASTES_CHECK(1 <= v && v <= 3);
  (void)v;
  return a[0] - 5 + b[0] - 1;
}
