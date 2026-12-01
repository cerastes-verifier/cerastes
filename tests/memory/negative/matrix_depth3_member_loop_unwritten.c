// expect: error uninitialized @ L23
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_loop.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 6 and 10: the array has no initializer and the loop writes only the cells v[i].m[1][0]; a cell it did not write is still uninitialized after it
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 6 and 10, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int fill(void)
{
  struct W v[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[i].m[1][0] = i;
    i = i + 1;
  }
  return v[1].m[0][0];  // <- here
}
