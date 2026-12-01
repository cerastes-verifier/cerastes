// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 13 (Three dimensions) and 16: the initializers of a local int c[2][3][4]: a nested list reads one of its values at a symbolic cell, a partial list zero-fills the rest of each row, of each matrix and the missing matrix ({{{1, 2, 3, 4}, {5}}, {{9}}}), and the empty list {} zeroes every cell; in C {0} does as well
// Pre-registered from record 0064 item 13 (Three dimensions: "nested initializers with C's zero fill") and item 6 (the zero fill is exact), before any run: verifies
#include <cerastes.h>

int nested(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, 0 <= r && r <= 9)
{
  int c[2][3][4] = {{{1, 2, 3, 4}, {5}}, {{9}}};
  return c[i][j][l];
}

int partial(void)
    CERASTES_ENSURES(r, r == 18)
{
  int c[2][3][4] = {{{1, 2, 3, 4}, {5}}, {{9}}};
  return c[0][0][3] + c[0][1][0] + c[0][1][1] + c[0][2][3] + c[1][0][0] + c[1][2][3];
}

int empty(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][3][4] = {};
  return c[0][0][0] + c[1][2][3];
}

#ifndef __cplusplus
int zero(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][3][4] = {0};
  return c[0][0][0] + c[1][2][3];
}
#endif
