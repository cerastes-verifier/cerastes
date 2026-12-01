// expect: error out-of-bounds @ L17
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member.c
// Pins: 0064 items 2 and 5: the third index of v[i].m[j][l] equal to 2 reaches no cell of the two-cell row: out-of-bounds at the first access
// Pre-registered from record 0064 items 2 and 5 (Part E), before any run: the one error
#include <cerastes.h>

struct M {
  int m[2][2];
};

int rw(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l <= 2)
    CERASTES_ENSURES(r, r == 5)
{
  struct M v[2];
  v[i].m[j][l] = 5;  // <- here
  return v[i].m[j][l];
}
