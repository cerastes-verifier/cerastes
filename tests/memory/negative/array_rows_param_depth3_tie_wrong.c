// expect: error division-by-zero @ L17
// expect: error division-by-zero @ L25
// expect: error division-by-zero @ L33
// expect: error division-by-zero @ L41
// expect: error division-by-zero @ L49
// expect: error division-by-zero @ L57
// expect: error division-by-zero @ L65
// expect: error division-by-zero @ L74
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_tie.c
// Pins: the division by the cell is division-by-zero when the tie does not hold: under owns_range (the tie is not made), another first, second or third index in the requires, symbolic indexes swapped or with another third index, two formals, and a reads_range in the requires that the ensures does not return Rows, one per function: bad_tie_owns: division-by-zero at L17; bad_tie_first: division-by-zero at L25; bad_tie_second: division-by-zero at L33; bad_tie_third: division-by-zero at L41; bad_tie_sym_swapped: division-by-zero at L49; bad_tie_sym_other_third: division-by-zero at L57; bad_tie_two_formals: division-by-zero at L65; bad_tie_reads_not_returned: division-by-zero at L74.
// Pre-registered from record 0064 item 7 and item 13 (Three dimensions: the tie of question 367 holds every index of the path, under reads_range and not under owns_range) and from audit round A3's measured output of w2/w2a_tie.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

int bad_tie_owns(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] != 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && (r == 0 || r == 10 / a[1][1][2]))  // <- here
{
  (void)n;
  return 0;
}

int bad_tie_first(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[0][1][2] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[1][1][2]))  // <- here
{
  (void)n;
  return 0;
}

int bad_tie_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][0][2] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[1][1][2]))  // <- here
{
  (void)n;
  return 0;
}

int bad_tie_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][1] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[1][1][2]))  // <- here
{
  (void)n;
  return 0;
}

int bad_tie_sym_swapped(int a[][2][3], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= i && i < n && i < 2 && 0 <= j && j < 2 && j < n && 0 <= l && l < 3 && a[i][j][l] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[j][i][l]))  // <- here
{
  (void)n;
  return 0;
}

int bad_tie_sym_other_third(int a[][2][3], int n, int i, int j, int l, int k)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= i && i < n && 0 <= j && j < 2 && 0 <= l && l < 3 && 0 <= k && k < 3 && a[i][j][l] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[i][j][k]))  // <- here
{
  (void)n;
  return 0;
}

int bad_tie_two_formals(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0 && a[0][1][2] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && (r == 0 || r == 10 / b[0][1][2]))  // <- here
{
  (void)n;
  (void)m;
  return 0;
}

int bad_tie_reads_not_returned(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0 && b[0][1][2] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && (r == 0 || r == 10 / b[0][1][2]))  // <- here
{
  (void)n;
  (void)m;
  return 0;
}
