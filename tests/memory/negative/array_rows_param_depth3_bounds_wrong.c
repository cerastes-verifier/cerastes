// expect: error out-of-bounds @ L22
// expect: error out-of-bounds @ L22
// expect: error out-of-bounds @ L22
// expect: error permission @ L22
// expect: error out-of-bounds @ L30
// expect: error out-of-bounds @ L39
// expect: error out-of-bounds @ L47
// expect: error out-of-bounds @ L56
// expect: error out-of-bounds @ L64
// expect: error permission @ L73
// expect: error permission @ L83
// expect: error out-of-bounds @ L92
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_bounds.c
// Pins: each index of a[i][j][l] outside its own block is out-of-bounds at the access, one function per index (the first, too high, from e2e3 probe c03a over int a[][2][2] and written in this file as put_first_high, which draws four rows at its line, the first index and, since the cell cannot be found, the second and the third index and the permission to write it, as the probe c2b bad_first_high did: a correction after the first run on j5, listed in report 11; the second and the third, too high and negative; a second index of 2 that fits the third bound is still outside the row count), a write under reads_range (permission), the dereference of the one-past-the-end address a[0][1][3] (permission) and a row decayed to a pointer indexed past its end (out-of-bounds). The probe functions that drew several rows at one line (a literal 0 beside the outside index) and those that need (void)q beside a pointer (warning #550 in C++) are not taken Rows, one per function: bad_first_high: out-of-bounds at L22; bad_second_high: out-of-bounds at L30; bad_second_neg: out-of-bounds at L39; bad_third_high: out-of-bounds at L47; bad_third_neg: out-of-bounds at L56; bad_second_fits_third: out-of-bounds at L64; bad_reads_write: permission at L73; bad_one_past_deref: permission at L83; bad_row_pointer_past: out-of-bounds at L92.
// Pre-registered from record 0064 item 13 (Three dimensions: one bound row per index step, each against the length of its own block; one past the end only at the last index) and item 5 and from audit round A3's measured output of c2/c2b_bounds.c and e2e3/c03a_oob_first.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

void put_first_high(int a[][2][2], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= i && i <= n && 0 <= j && j < 2 && 0 <= l && l < 2)
{
  a[i][j][l] = 5;  // <- here
}

int bad_second_high(int a[][2][3], int n, int j)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && 0 <= j && j <= 2)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  a[0][j][0] = 4;  // <- here
  return 0;
}

int bad_second_neg(int a[][2][3], int n, int j)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && -1 <= j && j < 2)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return a[0][j][0];  // <- here
}

int bad_third_high(int a[][2][3], int n, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && 0 <= l && l <= 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  a[0][1][l] = 4;  // <- here
  return 0;
}

int bad_third_neg(int a[][2][3], int n, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && -1 <= l && l < 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return a[0][1][l];  // <- here
}

int bad_second_fits_third(int a[][2][3], int n, int j)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && j == 2)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  a[0][j][0] = 4;  // <- here
  return 0;
}

int bad_reads_write(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  a[0][0][0] = 1;  // <- here
  return 0;
}

int bad_one_past_deref(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  int *q = &a[0][1][3];
  return *q;  // <- here
}

int bad_row_pointer_past(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  int *p = a[1][0];
  p[3] = 1;  // <- here
  return 0;
}
