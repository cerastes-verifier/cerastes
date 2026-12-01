// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_row_pass.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): the callee sets the row's second cell to seven, so a result of eight fails the postcondition
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]), before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

void set(int *q)
    CERASTES_REQUIRES(cerastes_owns_range(q, 2))
    CERASTES_ENSURES(cerastes_owns_range(q, 2) && q[1] == 7)
{
  q[1] = 7;
}

int use(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == 8)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  set(v[i].m[j]);
  return v[i].m[j][1];  // <- here
}
