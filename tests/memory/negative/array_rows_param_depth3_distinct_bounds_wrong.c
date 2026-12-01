// expect: error check @ L36
// expect: error check @ L44
// expect: error check @ L52
// expect: error postcondition @ L61
// expect: error precondition @ L68
// expect: error precondition @ L75
// expect: error precondition @ L82
// expect: error permission @ L88
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_distinct_bounds.c
// Pins: the neighbours of the cell written are not 9: c[1][2][2], c[1][1][3] and c[0][2][3] (check, one function each), get with its indexes swapped (postcondition), and each index or the count one past its bound at the call (precondition; permission for the count) Rows, one per function: bad_set_other_third: check at L36; bad_set_other_second: check at L44; bad_set_other_first: check at L52; bad_get_swapped: postcondition at L61; bad_set_second_past: precondition at L68; bad_set_third_past: precondition at L75; bad_set_first_past: precondition at L82; bad_set_count_past: permission at L88.
// Pre-registered from record 0064 item 13 (Three dimensions: pairwise distinct bounds: the cell of a[i][j][l] over int a[][3][4] is told apart by each index) and from audit round A3's measured output of x1/x16_distinct_bounds.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

int set(int a[][3][4], int n, int i, int j, int l, int v)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= i && i < n && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[i][j][l] == v && r == 0)
{
  (void)n;
  a[i][j][l] = v;
  return 0;
}

int get(int a[][3][4], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= i && i < n && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[i][j][l])
{
  (void)n;
  return a[i][j][l];
}

int bad_set_other_third(void)
{
  int c[2][3][4] = {};
  set(c, 2, 1, 2, 3, 9);
  CERASTES_CHECK(c[1][2][2] == 9);  // <- here
  return 0;
}

int bad_set_other_second(void)
{
  int c[2][3][4] = {};
  set(c, 2, 1, 2, 3, 9);
  CERASTES_CHECK(c[1][1][3] == 9);  // <- here
  return 0;
}

int bad_set_other_first(void)
{
  int c[2][3][4] = {};
  set(c, 2, 1, 2, 3, 9);
  CERASTES_CHECK(c[0][2][3] == 9);  // <- here
  return 0;
}

int bad_get_swapped(void)
    CERASTES_ENSURES(r, r == 9)
{
  int c[2][3][4] = {};
  c[1][2][3] = 9;
  return get(c, 2, 1, 2, 2);  // <- here
}

int bad_set_second_past(int j)
    CERASTES_REQUIRES(j == 3)
{
  int c[2][3][4] = {};
  return set(c, 2, 1, j, 2, 9);  // <- here
}

int bad_set_third_past(int l)
    CERASTES_REQUIRES(l == 4)
{
  int c[2][3][4] = {};
  return set(c, 2, 1, 2, l, 9);  // <- here
}

int bad_set_first_past(int i)
    CERASTES_REQUIRES(i == 2)
{
  int c[2][3][4] = {};
  return set(c, 2, i, 2, 3, 9);  // <- here
}

int bad_set_count_past(void)
{
  int c[2][3][4] = {};
  return set(c, 3, 2, 2, 3, 9);  // <- here
}
