// expect: error permission @ L57
// expect: error permission @ L63
// expect: error permission @ L69
// expect: error permission @ L76
// expect: error permission @ L82
// expect: error permission @ L88
// expect: error postcondition @ L97
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_pairing.c
// Pins: a range over matrices and a range over ROWS of one cube passed to one callee: g_mr(c, 2, c[1], 2) passes the matrices c[0..2) and the rows c[1][0..2), which are one object, once to own it (permission at the call; audit round A3 finding 2: the pairing of a range over matrices against a range over rows had no test at any level, and a mutant of it failed closed only at the callee's own precondition); the sibling forms (the first matrix, one row, symbolic count and index, own against read and read against own) and a wrong value after two reads (postcondition) Rows, one per function: bad_mr_inside: permission at L57; bad_mr_inside_first: permission at L63; bad_mr_inside_one_row: permission at L69; bad_mr_sym: permission at L76; bad_mr_ro: permission at L82; bad_mr_or: permission at L88; bad_mr_rr_value: postcondition at L97.
// Pre-registered from record 0064 item 13 (Three dimensions: the pairing row of two ranges over matrices compares the first cells) and item 8 and from audit round A3's measured output of p1/p1b_rows_matrices.c (split) (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line. ADAPTED, not measured in this form: the helper g_mr_rr bounds the cells it sums in its requires.
#include <cerastes.h>

int g_mr(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && a[0][1][2] == 1 && b[0][2] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  b[0][2] = 2;
  return 0;
}

int g_mr_ro(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && b[0][2] == 2 && r == a[0][1][2])
{
  (void)n;
  (void)m;
  b[0][2] = 2;
  return a[0][1][2];
}

int g_mr_or(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && a[0][1][2] == 1 && r == b[0][2])
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  return b[0][2];
}

int g_mr_rr(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0 && -1000 <= a[0][1][2] && a[0][1][2] <= 1000 && -1000 <= b[0][2] && b[0][2] <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && r == a[0][1][2] + b[0][2])
{
  (void)n;
  (void)m;
  return a[0][1][2] + b[0][2];
}

int bad_mr_inside(void)
{
  int c[2][2][3] = {};
  return g_mr(c, 2, c[1], 2);  // <- here
}

int bad_mr_inside_first(void)
{
  int c[2][2][3] = {};
  return g_mr(c, 1, c[0], 1);  // <- here
}

int bad_mr_inside_one_row(void)
{
  int c[2][2][3] = {};
  return g_mr(c, 2, c[1], 1);  // <- here
}

int bad_mr_sym(int n, int i)
    CERASTES_REQUIRES(1 <= n && n <= 2 && 0 <= i && i < 2)
{
  int c[2][2][3] = {};
  return g_mr(c, n, c[i], 2);  // <- here
}

int bad_mr_ro(void)
{
  int c[2][2][3] = {};
  return g_mr_ro(c, 2, c[1], 2);  // <- here
}

int bad_mr_or(void)
{
  int c[2][2][3] = {};
  return g_mr_or(c, 2, c[1], 2);  // <- here
}

int bad_mr_rr_value(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[0][1][2] = 5;
  c[1][0][2] = 4;
  return g_mr_rr(c, 2, c[1], 2);  // <- here
}
