#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  *(m[0] + 1) = 9;
  return m[1][1];
}
