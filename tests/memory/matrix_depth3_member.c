// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 2 and 3 (Part E; S48 (m): depth 3): v[i].m[j][l] over an array of structures whose member is a matrix has three index steps (the element, the member's row, the row's cell), written and read at symbolic indexes
// Pre-registered from record 0064 items 2 and 3 (Part E), before any run: verifies
#include <cerastes.h>

struct M {
  int m[2][2];
};

int rw(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 5)
{
  struct M v[2];
  v[i].m[j][l] = 5;
  return v[i].m[j][l];
}
