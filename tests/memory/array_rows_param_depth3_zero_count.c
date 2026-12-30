// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a count of zero of a range over matrices beside a frame and an invariant
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe q2a_zero_count.c, before this file's first run

#include <cerastes.h>

int ok_frame_guarded(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && (n == 0 || a[0][0][0] == 0))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && (n <= 0 || a[n - 1][1][2] == 4))
{
  if (n > 0)
  {
    a[n - 1][1][2] = 4;
  }
  return 0;
}

int ok_caller_zero(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  ok_frame_guarded(c, 0);
  return c[1][1][2];
}

int ok_caller_two(void)
    CERASTES_ENSURES(r, r == 4)
{
  int c[2][2][3] = {};
  ok_frame_guarded(c, 2);
  return c[1][1][2];
}
