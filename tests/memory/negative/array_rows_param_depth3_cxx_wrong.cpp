// expect: error postcondition @ L29
// expect: error unsequenced @ L35
// mode: c++20
// twin: tests/memory/array_rows_param_depth3_cxx.cpp
// Pins: a wrong claim and an unsequenced pair in C++ are refused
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

int bad_cxx()
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] {};
  m::wm(c, 2);
  return c[1][1][1];
}

int bad_cxx_seq()
{
  int c[2][2][3] {};
  return m::wm(c, 2) + c[0][1][2];
}
