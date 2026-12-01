// expect: error check @ L16
// expect: error postcondition @ L27
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_cells.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 2 and 3: a bool cell of the zero fill the write did not touch is false (the check fails), and the value read through the pointer member is x, four, not five
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 2 and 3, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct WB { int n; bool m[2][3]; };
struct WQ { int n; int *m[2][2]; };

int bools(void)
{
  struct WB v[2] = {};
  v[1].m[0][2] = true;
  CERASTES_CHECK(v[1].m[1][2]);  // <- here
  return (v[1].m[0][2] ? 1 : 0) * 0;
}

int ptrs(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 4;
  struct WQ v[2];
  v[i].m[j][l] = &x;
  return *v[i].m[j][l];  // <- here
}
