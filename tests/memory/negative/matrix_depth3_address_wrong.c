// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_address.c
// Pins: 0064 item 13 (Three dimensions): the value read back is the value written through the pointer to the cell c[i][j][l], nine, so a result of ten fails the postcondition of nine at the return
// Pre-registered from record 0064 item 13 (Three dimensions), before any run: the one error
#include <cerastes.h>

int addr(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, r == 9)
{
  int c[2][3][4];
  int *p = &c[i][j][l];
  *p = 9;
  return c[i][j][l] + 1;  // <- here
}
