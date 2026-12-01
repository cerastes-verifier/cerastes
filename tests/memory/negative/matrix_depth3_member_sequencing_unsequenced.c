// expect: error unsequenced @ L17
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_sequencing.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 11: the second write's last index j may be zero, so the two writes may be one object: unsequenced at the statement
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 11, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
{
  struct W v[2];
  int x = (v[i].m[0][0] = 1) + (v[i].m[0][j] = 2);  // <- here
  return x + 0 * v[i].m[0][0];
}
