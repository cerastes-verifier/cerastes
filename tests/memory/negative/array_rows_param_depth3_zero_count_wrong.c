// expect: error permission @ L12
// expect: error permission @ L25
// expect: error postcondition @ L50
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_zero_count.c
// Pins: a zero count gives no permission to any caller or loop
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe q2a_zero_count.c, before this file's first run

#include <cerastes.h>

int bad_frame_zero(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && a[0][0][0] == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_inv_zero(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (a[0][0][0] == 1 || a[0][0][0] != 1))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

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

int bad_caller_two(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  ok_frame_guarded(c, 2);
  return c[1][1][2];
}
