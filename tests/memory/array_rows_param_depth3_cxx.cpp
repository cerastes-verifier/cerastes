// expect: verified
// expect: native-ok
// mode: c++20
// Pins: a range over matrices in C++
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe z06_cxx.cpp, before this file's first run

#include <cerastes.h>

namespace m
{
using mat = int[2][3];

int wm(mat *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}
}  // namespace m

int ok_cxx()
    CERASTES_ENSURES(r, r == 7)
{
  int c[2][2][3] {};
  m::wm(c, 2);
  return c[0][1][2];
}
