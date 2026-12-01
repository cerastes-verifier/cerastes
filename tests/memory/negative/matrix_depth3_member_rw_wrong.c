// expect: error postcondition @ L20
// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_rw.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): the value read is the one written (five), so a result of six fails the postcondition, and the cell of the other element keeps its own value (five tens and six, not fifty-five)
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]), before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int rw(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 6)
{
  struct W v[2];
  v[i].m[j][l] = 5;
  return v[i].m[j][l];  // <- here
}

int apart(void)
    CERASTES_ENSURES(r, r == 55)
{
  struct W v[2];
  v[0].m[1][1] = 5;
  v[1].m[1][1] = 6;
  return v[0].m[1][1] * 10 + v[1].m[1][1];  // <- here
}
