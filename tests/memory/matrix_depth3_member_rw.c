// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): an array of structures whose element is { int n; int m[2][2]; }: the cell of v[i].m[j][l] is written and read at symbolic indexes; two elements and an element's cell and its other member are distinct objects
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 3 and 5 (the cell's own index at the member, one block per element), before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int rw(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 5)
{
  struct W v[2];
  v[i].m[j][l] = 5;
  return v[i].m[j][l];
}

int apart(void)
    CERASTES_ENSURES(r, r == 56)
{
  struct W v[2];
  v[0].m[1][1] = 5;
  v[1].m[1][1] = 6;
  return v[0].m[1][1] * 10 + v[1].m[1][1];
}

int member_apart(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 6)
{
  struct W v[2];
  v[i].n = 1;
  v[i].m[j][l] = 5;
  return v[i].n + v[i].m[j][l];
}
