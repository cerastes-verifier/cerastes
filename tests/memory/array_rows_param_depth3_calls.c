// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: calls of a range over matrices: a whole cube and a count of 3 of a cube of 4 (the fourth keeps its value), a symbolic count inside the cube, a forwarded parameter, and a declaration without a body whose contract states a value read (reads_range) or a value written (owns_range)
// Pre-registered from record 0064 items 8 and 13 (Three dimensions: calls, counts and forwarding of a range over matrices) and from audit round A3's measured output of c2/c2c_calls.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int rm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
{
  (void)n;
  return a[0][1][2];
}

int ext(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][0][0]);

int extw(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][0][0] == 3);

int ok_cube(void)
    CERASTES_ENSURES(r, r == 7)
{
  int c[2][2][3] = {};
  wm(c, 2);
  return rm(c, 2);
}

int ok_cube4_partial(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[4][2][3] = {};
  c[3][1][2] = 5;
  wm(c, 3);
  return c[3][1][2];
}

int ok_cube_sym_count(int n)
    CERASTES_REQUIRES(1 <= n && n <= 2)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return rm(c, n);
}

int ok_forward(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 7)
{
  wm(a, n);
  return rm(a, n);
}

int ok_ext(void)
    CERASTES_ENSURES(r, r == 4)
{
  int c[2][2][3] = {};
  c[0][0][0] = 4;
  return ext(c, 2);
}

int ok_extw(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  extw(c, 2);
  return c[0][0][0];
}
