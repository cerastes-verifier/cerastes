// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the other loop forms (`do`, `for` with `break`) over a range over matrices
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe l2e_forms.c, before this file's first run

#include <cerastes.h>

int ok_do0(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 1)
{
  (void)n;
  do
  {
    a[0][1][2] = 1;
  } while (0);
  return a[0][1][2];
}

int ok_do(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l < 3)
  CERASTES_DECREASES(3 - l)
  do
  {
    a[0][1][l] = 1;
    l = l + 1;
  } while (l < 3);
  return 0;
}

int ok_for(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int l;
  CERASTES_INVARIANT(0 <= l && l <= 3)
  CERASTES_DECREASES(3 - l)
  for (l = 0; l < 3; l = l + 1)
  {
    a[0][1][l] = 1;
  }
  return 0;
}

int ok_break(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3)
  CERASTES_DECREASES(3 - l)
  while (l < 3)
  {
    if (a[0][1][l] == 4)
    {
      break;
    }
    a[0][1][l] = 1;
    l = l + 1;
  }
  return 0;
}

int ok_switch(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && (r == 1 || r == 2))
{
  (void)n;
  switch (k)
  {
    case 0:
      a[0][0][0] = 1;
      break;
    default:
      a[0][0][0] = 2;
      break;
  }
  return a[0][0][0];
}

int ok_ptr_in_loop(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[0][0][0] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  (void)n;
  int *q = &a[1][1][2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[0][0][0] == 4 && q == &a[1][1][2])
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    *q = i;
    i = i + 1;
  }
  return a[0][0][0];
}
