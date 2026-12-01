// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5: the address of a cell, &v[i].m[j][l], is a pointer to that cell: a write through it is the cell's value
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5 (&a[i] of a cell), before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 9)
{
  struct W v[2];
  v[i].m[j][l] = 0;
  int *q = &v[i].m[j][l];
  *q = 9;
  return v[i].m[j][l];
}
