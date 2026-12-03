#include <cerastes.h>
int f(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n) && r == m[1][2])
{
  return *(m[1] + 2);
}
int g(void)
    CERASTES_ENSURES(r, r == 6)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int *q = m[1] + 2;
  return *q;
}
