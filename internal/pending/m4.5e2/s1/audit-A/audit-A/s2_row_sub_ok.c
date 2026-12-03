#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int *e = m[1] + 3;
  return *(e - 2);
}
