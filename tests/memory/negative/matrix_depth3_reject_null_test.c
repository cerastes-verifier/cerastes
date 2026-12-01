// expect: rejected cerastes-array_address_null_test @ L15
// expect: rejected cerastes-array_address_null_test @ L21
// expect: rejected cerastes-array_address_null_test @ L28
// expect: rejected cerastes-array_address_null_test @ L34
// expect: rejected cerastes-array_address_null_test @ L41
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_address.c
// Pins: 0064 item 13 (Three dimensions: "Carried over as written": the truth tests and null comparisons "of a matrix c[i] as of a row c[i][j] and of a cell's address") and item 5 (question 322): a truth test or a null comparison of a ROW of a local cube is `array_address_null_test` as it is at two dimensions (matrix_row_null_test.c): c[0][0] == 0, c[1][1] != (int *)0 and !c[i][j]; and of a MATRIX c[i] alike (c[0] == 0 and c[i] != 0), which edg-backend's gate-open probes measured
// Pre-registered from record 0064 item 13 (Three dimensions) and item 5, and edg-backend's report 2 (its table row `if (c[i][j])`, `if (c[i])`, `c[i][j] == 0`, `c[i] != 0`, `!c[i][j]`: refused, array_address_null_test), before any run: array_address_null_test at each comparison (the forms of matrix_row_null_test.c and the `!` of matrix_row_truth_a.c, on a row and on a matrix of a cube)
#include <cerastes.h>

int eq(void)
{
  int c[2][3][4] = {};
  return c[0][0] == 0;  // <- here
}

int ne(void)
{
  int c[2][3][4] = {};
  return c[1][1] != (int *)0;  // <- here
}

int not_row(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3)
{
  int c[2][3][4] = {};
  return !c[i][j];  // <- here
}

int eq_matrix(void)
{
  int c[2][3][4] = {};
  return c[0] == 0;  // <- here
}

int ne_matrix(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  int c[2][3][4] = {};
  return c[i] != 0;  // <- here
}
