// expect: error unsequenced @ L22
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_seq_guarded.c
// Pins: an unguarded access beside the writing call is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe f07_guarded_call.c, before this file's first run

#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int bad_guarded(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && a[0][1][2] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  return (k > 0 ? wm(a, n) : 0) + a[0][1][2];
}
