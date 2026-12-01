// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 4 (initializers): a braced initializer of the array of structures gives the listed cells and C's zero fill gives the rest, which the checks read (a listed cell, a member of the second element, an unlisted cell of it)
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and the initializer rule of item 4, before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(void)
    CERASTES_ENSURES(r, r == 6)
{
  struct W v[2] = {{1, {{2, 3}, {4, 5}}}, {6, {}}};
  CERASTES_CHECK(v[0].m[1][0] == 4);
  CERASTES_CHECK(v[1].n == 6);
  CERASTES_CHECK(v[1].m[1][1] == 0);
  return v[1].n;
}
