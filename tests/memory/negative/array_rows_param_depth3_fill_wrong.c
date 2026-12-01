// expect: error out-of-bounds @ L23
// expect: error out-of-bounds @ L39
// expect: error permission @ L55
// expect: error check @ L74
// expect: error check @ L89
// expect: error postcondition @ L108
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_fill.c
// Pins: the fill with the second or the third loop one step too long (out-of-bounds at the write), a write under reads_range (permission), a false check after the loop and one inside it (check: no vacuity), and a value claim the fill does not make (postcondition). The probe function whose first loop ran to n inclusive drew five rows (one an overflow) and is not taken Rows, one per function: bad_fill_second: out-of-bounds at L23; bad_fill_third: out-of-bounds at L39; bad_fill_reads: permission at L55; bad_fill_vacuity: check at L74; bad_fill_body_vacuity: check at L89; bad_fill_value_claim: postcondition at L108.
// Pre-registered from record 0064 item 10 (loops) and item 13 (Three dimensions: the fill loop over matrices) and from audit round A3's measured output of l1/l1a_fill.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

int bad_fill_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 3)
  CERASTES_DECREASES(3 - j)
  while (j < 3)
  {
    a[0][j][0] = 0;  // <- here
    j = j + 1;
  }
  return 0;
}

int bad_fill_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 4)
  CERASTES_DECREASES(4 - l)
  while (l < 4)
  {
    a[0][1][l] = 0;  // <- here
    l = l + 1;
  }
  return 0;
}

int bad_fill_reads(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 0)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3)
  CERASTES_DECREASES(3 - l)
  while (l < 3)
  {
    a[0][1][l] = 0;  // <- here
    l = l + 1;
  }
  return 0;
}

int bad_fill_vacuity(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3)
  CERASTES_DECREASES(3 - l)
  while (l < 3)
  {
    a[0][1][l] = 0;
    l = l + 1;
  }
  CERASTES_CHECK(1 == 2);  // <- here
  return 0;
}

int bad_fill_body_vacuity(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3)
  CERASTES_DECREASES(3 - l)
  while (l < 3)
  {
    a[0][1][l] = 0;
    CERASTES_CHECK(1 == 2);  // <- here
    l = l + 1;
  }
  return 0;
}

int bad_fill_value_claim(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 5)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 5)
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3)
  CERASTES_DECREASES(3 - l)
  while (l < 3)
  {
    a[1][0][l] = 0;
    l = l + 1;
  }
  return a[1][0][0];  // <- here
}
