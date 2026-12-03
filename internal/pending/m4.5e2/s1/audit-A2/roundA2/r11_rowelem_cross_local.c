#include <cerastes.h>
int g(void)
    CERASTES_ENSURES(r, r == 4)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int *q = m[0] + 3;
  return *q;
}
