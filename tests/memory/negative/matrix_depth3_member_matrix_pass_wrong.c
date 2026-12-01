// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_matrix_pass.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): the callee sets the cell a[1][0] to five, so a result of six fails the postcondition
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]), before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

void set(int a[][2], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][0] == 5)
{
  a[n - 1][0] = 5;
}

int use(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 6)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  set(v[i].m, 2);
  return v[i].m[1][0];  // <- here
}
