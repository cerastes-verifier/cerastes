#include <cerastes.h>
int *f(void)
{
  int a[3] = {1, 2, 3};
  int *e = a + 3;
  return e - 1;
}
