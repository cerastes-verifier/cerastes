// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and the row parameter of item 9: the matrix member v[i].m is passed whole to a row parameter int a[][2] under owns_range(a, n): the callee's write is the member's cell
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 9's position (iii), before any run: verifies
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
    CERASTES_ENSURES(r, r == 5)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  set(v[i].m, 2);
  return v[i].m[1][0];
}
