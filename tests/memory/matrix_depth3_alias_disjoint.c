// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 13, 7 and 8 (audit round A1 finding 3 (c)): the five calls of the alias twins with their objects disjoint: a cell and a row of another row, two rows, a cell and another matrix, a row and another matrix, two matrices (of c[2][2][3]); each pairing row holds and each callee's written value reaches the caller by name
// Pre-registered from record 0064 items 13 (Three dimensions: the call positions) and 7 and 8 (the pairing rows), audit round A1 finding 3 (c), before any run: verifies
#include <cerastes.h>

void cell_and_row(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns_range(q, 3))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns_range(q, 3) && *p == 1 && q[0] == 2)
{
  *p = 1;
  q[0] = 2;
}

void two_rows(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && cerastes_owns_range(q, 3))
    CERASTES_ENSURES(cerastes_owns_range(p, 3) && cerastes_owns_range(q, 3) && p[0] == 1 && q[0] == 2)
{
  p[0] = 1;
  q[0] = 2;
}

void cell_and_mat(int *p, int a[][3])
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns_range(a, 2) && *p == 1 && a[0][0] == 2)
{
  *p = 1;
  a[0][0] = 2;
}

void row_and_mat(int *p, int a[][3])
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 3) && cerastes_owns_range(a, 2) && p[0] == 1 && a[0][0] == 2)
{
  p[0] = 1;
  a[0][0] = 2;
}

void two_mats(int a[][3], int b[][3])
    CERASTES_REQUIRES(cerastes_owns_range(a, 2) && cerastes_owns_range(b, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && cerastes_owns_range(b, 2) && a[0][0] == 1 && b[0][0] == 2)
{
  a[0][0] = 1;
  b[0][0] = 2;
}

int cell_row(void)
{
  int c[2][2][3] = {};
  cell_and_row(&c[1][0][1], c[1][1]);
  CERASTES_CHECK(c[1][0][1] == 1 && c[1][1][0] == 2);
  return 0;
}

int rows(void)
{
  int c[2][2][3] = {};
  two_rows(c[1][0], c[1][1]);
  CERASTES_CHECK(c[1][0][0] == 1 && c[1][1][0] == 2);
  return 0;
}

int cell_matrix(void)
{
  int c[2][2][3] = {};
  cell_and_mat(&c[0][1][1], c[1]);
  CERASTES_CHECK(c[0][1][1] == 1 && c[1][0][0] == 2);
  return 0;
}

int row_matrix(void)
{
  int c[2][2][3] = {};
  row_and_mat(c[0][1], c[1]);
  CERASTES_CHECK(c[0][1][0] == 1 && c[1][0][0] == 2);
  return 0;
}

int matrices(void)
{
  int c[2][2][3] = {};
  two_mats(c[0], c[1]);
  CERASTES_CHECK(c[0][0][0] == 1 && c[1][0][0] == 2);
  return 0;
}
