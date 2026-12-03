#include <cerastes.h>
int f(void)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int *q = *(m + 1);
  return *q;
}
