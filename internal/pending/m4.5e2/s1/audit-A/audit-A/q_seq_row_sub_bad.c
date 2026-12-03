#include <cerastes.h>
int f(void)
{
  int m[2][2] = {{0, 0}, {0, 0}};
  int n = -1;
  return *(m[1] - n) + (m[1][1] = 5);
}
