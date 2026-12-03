#include <cerastes.h>
int f(void)
{
  int a[3] = {1, 2, 3};
  int *q = a + 4 - 2;
  return *q;
}
