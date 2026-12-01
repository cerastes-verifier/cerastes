// expect: error lifetime @ L29
// expect: error lifetime @ L36
// expect: error lifetime @ L43
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_lent_back.c
// Pins: 0064 item 13 (Three dimensions: the scope exit's marked rows) and items 3, 5 and 8 (the cube's analogue of matrix_lent_kept_lifetime.c): a callee whose contract takes a cell, a row or a matrix of the cube int c[2][2][2] and does NOT give it back keeps it: at the scope exit the caller's cube may still be in use (`lifetime`, at the `return` of each function: the scope exit's marked rows come before its exhales)
// Pre-registered from record 0064 item 13 (Three dimensions) and the precedent matrix_lent_kept_lifetime.c, before any run: three lifetime errors, one per function, at the return
#include <cerastes.h>

void keep_cell([[maybe_unused]] int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
{
}

void keep_row([[maybe_unused]] int *q)
    CERASTES_REQUIRES(cerastes_owns_range(q, 2))
{
}

void keep_rows([[maybe_unused]] int a[][2])
    CERASTES_REQUIRES(cerastes_owns_range(a, 1))
{
}

int cell(void)
{
  int c[2][2][2] = {{{1, 2}}};
  keep_cell(&c[1][1][1]);
  return c[0][0][0];  // <- here
}

int row(void)
{
  int c[2][2][2] = {{{1, 2}}};
  keep_row(c[1][1]);
  return c[0][0][0];  // <- here
}

int rows(void)
{
  int c[2][2][2] = {{{1, 2}}};
  keep_rows(c[1]);
  return c[0][0][0];  // <- here
}
