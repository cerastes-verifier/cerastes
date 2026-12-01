// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 item 13 (Three dimensions; item 5's one-past rule): &c[i][j][l] formed for a cell inside the cube is a pointer to that cell (the first and second bound strictly inside, the third against the row's own length), a write through it is the write to c[i][j][l], and the cell is read back by name; one past the end is allowed at the LAST index of an address taken as a value (&c[i][j][4] of a four-cell row)
// Pre-registered from record 0064 item 13 (Three dimensions: "One past the end is allowed ... only at the LAST index of an address taken as a value"), before any run: verifies
#include <cerastes.h>

int addr(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, r == 9)
{
  int c[2][3][4];
  int *p = &c[i][j][l];
  *p = 9;
  return c[i][j][l];
}

int end_ok(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l <= 4)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][3][4];
  [[maybe_unused]] int *p = &c[i][j][l];
  return 0;
}
