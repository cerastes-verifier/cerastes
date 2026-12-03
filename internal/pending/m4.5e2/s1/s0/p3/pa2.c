#include <cerastes.h>

int use(void)
{
  int m[2][3] = {{0, 0, 0}, {0, 0, 0}};
  int (*q)[3] = m;
  return q == m;
}
