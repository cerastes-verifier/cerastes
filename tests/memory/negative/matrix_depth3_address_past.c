// expect: error out-of-bounds @ L14
// expect: error out-of-bounds @ L22
// expect: error out-of-bounds @ L30
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_address.c
// Pins: 0064 item 13 (Three dimensions: "the first and the second index are strict there too, since the matrix c[i] and the row c[i][j] are places that must exist"): one past the end is allowed only at the LAST index of an address taken as a value, so &c[i][0][0] with i == 2 (the first index), &c[i][j][0] with j == 3 (the second) and &c[i][j][l] with l == 5 (the third, one past the one-past) are each out-of-bounds, one per function, and nothing else is reported on the path
// Pre-registered from record 0064 item 13 (Three dimensions), before any run: out-of-bounds at each line
#include <cerastes.h>

int first(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  int c[2][3][4];
  [[maybe_unused]] int *p = &c[i][0][0];  // <- here
  return 0;
}

int second(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j <= 3)
{
  int c[2][3][4];
  [[maybe_unused]] int *p = &c[i][j][0];  // <- here
  return 0;
}

int third(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l <= 5)
{
  int c[2][3][4];
  [[maybe_unused]] int *p = &c[i][j][l];  // <- here
  return 0;
}
