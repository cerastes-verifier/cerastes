// expect: error postcondition @ L76
// expect: error out-of-bounds @ L84
// expect: error out-of-bounds @ L93
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_spellings.c
// Pins: the same spellings: the value after six calls is 6, and a claim of 5 fails (postcondition); a typedef'd spelling carries its inner bounds (the second index and the third are checked against the row and the matrix of the typedef) Rows, one per function: bad_call_all: postcondition at L76; bad_s6_typedef_second: out-of-bounds at L84; bad_s4_typedef_third: out-of-bounds at L93.
// Pre-registered from record 0064 items 2 and 13 (Three dimensions: the three spellings and the ones through a typedef) and item 5 and from audit round A3's measured output of f1/f06_spell_calls.c and c2/c2a_spell.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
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

int bad_call_all(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  s1(c, 2);
  s2(c, 2);
  s3(c, 2);
  s4(c, 2);
  s5(c, 2);
  s6(c, 2);
  return c[1][1][2];  // <- here
}

int bad_s6_typedef_second(mat a[2], int n, int j)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && j == 2)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  a[1][j][0] = 1;  // <- here
  return 0;
}

int bad_s4_typedef_third(mat *a, int n, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && l == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  a[1][1][l] = 1;  // <- here
  return 0;
}
