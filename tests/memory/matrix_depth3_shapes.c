// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 item 13 (Three dimensions: "the name holds the cell type and EVERY inner bound, so two element types never share a method"): a function that holds two local cubes of different cell types (a short and an int) and one that holds two cubes of one cell type and two inner shapes (int [2][3][4] and int [2][4][3]); each cube has its own trusted allocation and its own length facts, so each cell is written and read back at its own indexes
// Pre-registered from record 0064 item 13 (Three dimensions), before any run: verifies
#include <cerastes.h>

int types(void)
    CERASTES_ENSURES(r, r == 3)
{
  short s[2][2][2];
  int a[2][3][4];
  s[1][1][1] = 1;
  a[1][2][3] = 2;
  return s[1][1][1] + a[1][2][3];
}

int shapes(void)
    CERASTES_ENSURES(r, r == 5)
{
  int a[2][3][4];
  int b[2][4][3];
  a[1][2][3] = 2;
  b[1][3][2] = 3;
  return a[1][2][3] + b[1][3][2];
}
