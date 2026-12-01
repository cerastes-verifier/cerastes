// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 2 and 13 (Part E; depth 3): a row parameter whose row is itself a matrix (int a[][2][3]) holds n elements of int[2][3] under owns_range, a[i][j][l] is written and read in a contract, and the matrix c[2][2][3] is passed with the count 2
// Pre-registered from record 0064 items 2 and 13 (Part E), before any run: verifies
#include <cerastes.h>

void put(int a[][2][3], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= i && i < n && 0 <= j && j < 2 && 0 <= l && l < 3)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[i][j][l] == 5)
{
  (void)n;
  a[i][j][l] = 5;
}

int use(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {{{0, 0, 0}, {0, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}};
  put(c, 2, 1, 1, 2);
  return c[1][1][2];
}
