// expect: error permission @ L67
// expect: error permission @ L73
// expect: error permission @ L80
// expect: error permission @ L86
// expect: error permission @ L92
// expect: error postcondition @ L100
// expect: error permission @ L106
// expect: error permission @ L112
// expect: error permission @ L118
// expect: error permission @ L125
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_pairing_cell.c
// Pins: the alias traps of a range over matrices: a cell inside the matrices (the first, the last, a symbolic one, with a read on either side), and a range of scalars that is a row of the cube, starts in the middle of it, is its last cell or is symbolic (permission at the call), and a wrong value after two reads (postcondition) Rows, one per function: bad_mc_inside: permission at L67; bad_mc_inside_first: permission at L73; bad_mc_sym: permission at L80; bad_mc_ro: permission at L86; bad_mc_or: permission at L92; bad_mc_rr_value: postcondition at L100; bad_ms_row: permission at L106; bad_ms_mid: permission at L112; bad_ms_last_cell: permission at L118; bad_ms_sym: permission at L125.
// Pre-registered from record 0064 item 13 (Three dimensions: the pairing row of a range over matrices against a cell or a range of scalars) and item 8 and from audit round A3's measured output of p1/p1a_cell_scalar.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line. ADAPTED, not measured in this form: the helper g_mc_rr bounds the cells it sums in its requires.
#include <cerastes.h>

int g_mc(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*q) && a[0][1][2] == 1 && *q == 2 && r == 0)
{
  (void)n;
  a[0][1][2] = 1;
  *q = 2;
  return 0;
}

int g_ms(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && a[0][1][2] == 1 && p[0] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  p[0] = 2;
  return 0;
}

int g_mc_rr(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads(*q) && n > 0 && -1000 <= a[0][1][2] && a[0][1][2] <= 1000 && -1000 <= *q && *q <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads(*q) && r == a[0][1][2] + *q)
{
  (void)n;
  return a[0][1][2] + *q;
}

int g_mc_ro(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_owns(*q) && *q == 2 && r == a[0][1][2])
{
  (void)n;
  *q = 2;
  return a[0][1][2];
}

int g_mc_or(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads(*q) && a[0][1][2] == 1 && r == *q)
{
  (void)n;
  a[0][1][2] = 1;
  return *q;
}

int bad_mc_inside(void)
{
  int c[2][2][3] = {};
  return g_mc(c, 2, &c[1][1][2]);  // <- here
}

int bad_mc_inside_first(void)
{
  int c[2][2][3] = {};
  return g_mc(c, 1, &c[0][0][0]);  // <- here
}

int bad_mc_sym(int n, int i, int j, int l)
    CERASTES_REQUIRES(1 <= n && n <= 2 && 0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 3)
{
  int c[2][2][3] = {};
  return g_mc(c, n, &c[i][j][l]);  // <- here
}

int bad_mc_ro(void)
{
  int c[2][2][3] = {};
  return g_mc_ro(c, 2, &c[1][1][2]);  // <- here
}

int bad_mc_or(void)
{
  int c[2][2][3] = {};
  return g_mc_or(c, 2, &c[1][1][2]);  // <- here
}

int bad_mc_rr_value(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[0][1][2] = 5;
  return g_mc_rr(c, 2, &c[0][1][2]);  // <- here
}

int bad_ms_row(void)
{
  int c[2][2][3] = {};
  return g_ms(c, 2, c[1][1], 3);  // <- here
}

int bad_ms_mid(void)
{
  int c[2][2][3] = {};
  return g_ms(c, 2, &c[1][1][1], 2);  // <- here
}

int bad_ms_last_cell(void)
{
  int c[2][2][3] = {};
  return g_ms(c, 2, &c[1][1][2], 1);  // <- here
}

int bad_ms_sym(int n, int i, int j)
    CERASTES_REQUIRES(1 <= n && n <= 2 && 0 <= i && i < 2 && 0 <= j && j < 2)
{
  int c[2][2][3] = {};
  return g_ms(c, n, c[i][j], 3);  // <- here
}
