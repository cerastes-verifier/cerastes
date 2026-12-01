// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 item 13 (Three dimensions: the scope exit) and items 3, 5 and 8: a cell &c[1][1][1], a row c[1][1] and a matrix c[1] of a local cube int c[2][2][2] (the smallest cube that shows the rule: a call over a fully initialized cube is slow) given to a callee whose contract takes the permission and gives it back are the caller's again at the scope exit: nothing may still be in use when the cube's lifetime ends, so the three lifetime rows of the scope exit hold
// Pre-registered from record 0064 item 13 (Three dimensions) and the scope exit of items 6 and 8, before any run: verifies
#include <cerastes.h>

void give_cell([[maybe_unused]] int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
}

void give_row([[maybe_unused]] int *q)
    CERASTES_REQUIRES(cerastes_owns_range(q, 2))
    CERASTES_ENSURES(cerastes_owns_range(q, 2))
{
}

void give_rows([[maybe_unused]] int a[][2])
    CERASTES_REQUIRES(cerastes_owns_range(a, 1))
    CERASTES_ENSURES(cerastes_owns_range(a, 1))
{
}

int cell(void)
    CERASTES_ENSURES(r, r == 10)
{
  int c[2][2][2] = {{{1, 2}}};
  give_cell(&c[1][1][1]);
  c[1][1][1] = 9;
  return c[1][1][1] + c[0][0][0];
}

int row(void)
    CERASTES_ENSURES(r, r == 2)
{
  int c[2][2][2] = {{{1, 2}}};
  give_row(c[1][1]);
  return c[0][0][1];
}

int rows(void)
    CERASTES_ENSURES(r, r == 2)
{
  int c[2][2][2] = {{{1, 2}}};
  give_rows(c[1]);
  return c[0][0][1];
}
