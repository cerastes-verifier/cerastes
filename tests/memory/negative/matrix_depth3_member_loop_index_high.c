// expect: error out-of-bounds @ L20
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_loop.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5: in the loop's second iteration the third index i + 1 is two, which reaches no cell of the two-cell row: out-of-bounds at the write
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int fill(void)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[i].m[1][i + 1] = i;  // <- here
    i = i + 1;
  }
  return i + 0 * v[0].m[0][0];
}
