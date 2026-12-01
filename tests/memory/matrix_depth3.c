// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 2 and 3 (Part E; S48 (m): depth 3 verifies in about 10 s a program): a local int c[2][3][4] has three index steps, each a block of its own (the outer block's slot i holds the member-0 block of three slots, each of which holds the member-0 block of four cells); c[i][j][l] is written and read at symbolic indexes, and c[1][2][3] at the last cell
// Pre-registered from record 0064 items 2 and 3 (Part E), before any run: verifies
#include <cerastes.h>

int cube(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][3][4];
  c[i][j][l] = 5;
  return c[i][j][l];
}

int corner(void)
    CERASTES_ENSURES(r, r == 7)
{
  int c[2][3][4];
  c[1][2][3] = 7;
  return c[1][2][3];
}
