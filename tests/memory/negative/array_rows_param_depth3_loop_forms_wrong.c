// expect: error out-of-bounds @ L20
// expect: error postcondition @ L40
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_loop_forms.c
// Pins: the other loop forms keep nothing that the body writes
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe l2e_forms.c, before this file's first run

#include <cerastes.h>

int bad_do_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3)
  CERASTES_DECREASES(4 - l)
  do
  {
    a[0][1][l] = 1;
    l = l + 1;
  } while (l < 4);
  return 0;
}

int bad_ptr_in_loop(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  (void)n;
  int *q = &a[1][1][2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    *q = i;
    i = i + 1;
  }
  return a[1][1][2];
}
