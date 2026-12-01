// expect: error out-of-bounds @ L14
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_shapes.c
// Pins: 0064 item 13 (Three dimensions: the name of the trusted allocation holds EVERY inner bound): the index l may be 3, which is inside the first cube's four-cell rows and outside the second cube's three-cell rows: the write to b[0][j][l] is out-of-bounds at its third index, so the second cube's length facts are its own (a method shared by the two shapes would state one length for both and verify it)
// Pre-registered from record 0064 item 13 (Three dimensions), before any run: the one error
#include <cerastes.h>

int f(int j, int l)
    CERASTES_REQUIRES(0 <= j && j < 4 && 0 <= l && l < 4)
{
  int a[2][3][4];
  int b[2][4][3];
  a[0][0][l] = 1;
  b[0][j][l] = 1;  // <- here
  return a[0][0][l] + b[0][j][l];
}
