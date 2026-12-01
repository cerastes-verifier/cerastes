// expect: rejected cerastes-array_address_null_test @ L34
// expect: rejected cerastes-array_address_null_test @ L44
// expect: rejected cerastes-array_address_null_test @ L54
// expect: rejected cerastes-array_address_null_test @ L64
// expect: rejected cerastes-array_address_null_test @ L74
// expect: rejected cerastes-array_address_null_test @ L84
// expect: frontend-warning boolean_controlling_expr_is_constant @ L34
// expect: frontend-warning boolean_controlling_expr_is_constant @ L44
// expect: frontend-warning boolean_controlling_expr_is_constant @ L54
// expect: frontend-warning boolean_controlling_expr_is_constant @ L64
// expect: frontend-warning boolean_controlling_expr_is_constant @ L74
// expect: frontend-warning boolean_controlling_expr_is_constant @ L84
// mode: c23; platform: macos
// c-only: the C half of a pair: the tags and warnings of the same program differ in C++ (matrix_row_truth_const_assert_<platform>.cpp)
// twin: tests/memory/matrix_global.c
// Pins: 0064 item 5 (question 322; question 395): the six `assert` forms of matrix_row_truth_const_c.c (an assert of a constant-index row or element address, on a global matrix, the matrix member of a global structure and a `static` local matrix), moved here because `assert` is the platform's own macro and what the front end folds differs between macOS and glibc: this is the macos file, with the tags macos gives; both platforms reject all six programs (fail closed), and the tag at the same line is the only difference
// Pre-registered from the failing run on macOS (CI run 46049660361, build/m4.5e1e2e/q395/mac-run.txt: the tags macOS gives at the same lines), before the first run of this file: the frontend-warning rows registered as the Linux file has them, not yet measured on macOS
#include <assert.h>
#include <cerastes.h>

int g[2][3];
struct U {
  int n;
  int m[2][3];
};
struct U gu;

int f_b_assert_row(int i, int j, int c)
    CERASTES_REQUIRES(cerastes_owns(g) && 0 <= i && i < 2 && 0 <= j && j < 3)
    CERASTES_ENSURES(cerastes_owns(g))
{
  int r = 0;
  int k = 0;
  assert(g[1]);  // <- here
  return r + k;
}

int f_b_assert_elem(int i, int j, int c)
    CERASTES_REQUIRES(cerastes_owns(g) && 0 <= i && i < 2 && 0 <= j && j < 3)
    CERASTES_ENSURES(cerastes_owns(g))
{
  int r = 0;
  int k = 0;
  assert(&g[1][2]);  // <- here
  return r + k;
}

int f_e_assert_row(int i, int j, int c)
    CERASTES_REQUIRES(cerastes_owns(gu) && 0 <= i && i < 2 && 0 <= j && j < 3)
    CERASTES_ENSURES(cerastes_owns(gu))
{
  int r = 0;
  int k = 0;
  assert(gu.m[1]);  // <- here
  return r + k;
}

int f_e_assert_elem(int i, int j, int c)
    CERASTES_REQUIRES(cerastes_owns(gu) && 0 <= i && i < 2 && 0 <= j && j < 3)
    CERASTES_ENSURES(cerastes_owns(gu))
{
  int r = 0;
  int k = 0;
  assert(&gu.m[1][2]);  // <- here
  return r + k;
}

int f_f_assert_row(int i, int j, int c)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3)
{
  static int sm[2][3];
  int r = 0;
  int k = 0;
  assert(sm[1]);  // <- here
  return r + k;
}

int f_f_assert_elem(int i, int j, int c)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3)
{
  static int sm[2][3];
  int r = 0;
  int k = 0;
  assert(&sm[1][2]);  // <- here
  return r + k;
}
