// expect: error invariant-entry @ L20
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_loop.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 8: the invariant claims the cell is eight and it is seven at the loop's entry: invariant-entry at the invariant
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 8, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct W v[2] = {};
  v[0].m[1][1] = 7;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(v[0].m[1][1] == 8)  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[1].m[0][i] = 0;
    i = i + 1;
  }
  return v[0].m[1][1] - 5;
}
