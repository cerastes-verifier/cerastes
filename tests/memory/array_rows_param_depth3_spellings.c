// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the six spellings of a row parameter whose row is a matrix (int a[][2][3], int a[5][2][3], int (*a)[2][3], mat *a, mat a[] and mat a[2] with typedef int mat[2][3]): each takes a range, writes a cell and is called with a local cube and forwarded to the others. NAMED DEPARTURE from the one-call-per-function rule: ok_call_all makes six calls over a 12-cell cube (measured in the probe, 21 s as one file)
// Pre-registered from record 0064 items 2 and 13 (Three dimensions: the three spellings and the ones through a typedef) and item 5 and from audit round A3's measured output of f1/f06_spell_calls.c and c2/c2a_spell.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

typedef int mat[2][3];

int s1(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1 && r == 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
  return 1;
}

int s2(int a[5][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1 && r == 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
  return 1;
}

int s3(int (*a)[2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1 && r == 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
  return 1;
}

int s4(mat *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1 && r == 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
  return 1;
}

int s5(mat a[], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1 && r == 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
  return 1;
}

int s6(mat a[2], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1 && r == 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
  return 1;
}

int ok_s1(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 1 && a[1][1][2] == 1)
{
  (void)n;
  a[1][1][2] = 1;
  return a[1][1][2];
}

int ok_s2(int a[5][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 1 && a[1][1][2] == 1)
{
  (void)n;
  a[1][1][2] = 1;
  return a[1][1][2];
}

int ok_s3(int (*a)[2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 1 && a[1][1][2] == 1)
{
  (void)n;
  a[1][1][2] = 1;
  return a[1][1][2];
}

int ok_s4(mat *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 1 && a[1][1][2] == 1)
{
  (void)n;
  a[1][1][2] = 1;
  return a[1][1][2];
}

int ok_s5(mat a[], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 1 && a[1][1][2] == 1)
{
  (void)n;
  a[1][1][2] = 1;
  return a[1][1][2];
}

int ok_s6(mat a[2], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 1 && a[1][1][2] == 1)
{
  (void)n;
  a[1][1][2] = 1;
  return a[1][1][2];
}

int ok_call_all(void)
    CERASTES_ENSURES(r, r == 6)
{
  int c[5][2][3] = {};
  s1(c, 2);
  s2(c, 2);
  s3(c, 2);
  s4(c, 2);
  s5(c, 2);
  s6(c, 2);
  return c[1][1][2];
}

int ok_forward_spellings(mat *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 3)
{
  s1(a, n);
  s5(a, n);
  s2(a, n);
  return a[1][1][2];
}
