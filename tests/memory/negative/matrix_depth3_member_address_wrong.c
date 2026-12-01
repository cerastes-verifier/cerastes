// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_address.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5: the write through the cell's address is nine, so a result of eight fails the postcondition
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 8)
{
  struct W v[2];
  v[i].m[j][l] = 0;
  int *q = &v[i].m[j][l];
  *q = 9;
  return v[i].m[j][l];  // <- here
}
