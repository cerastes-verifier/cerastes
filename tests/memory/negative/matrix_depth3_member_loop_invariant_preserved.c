// expect: error invariant-preserved @ L20
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_loop.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 8: the body writes the very cell the invariant reads, so the claim holds at the entry and is not preserved: invariant-preserved at the invariant
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 8, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  v[0].m[1][1] = 7;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(v[0].m[1][1] == 7)  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[0].m[1][1] = i;
    i = i + 1;
  }
  return v[0].m[1][1] - 5;
}
