#include <cerastes.h>
int f(void)
{
  int a[3] = {1, 2, 3};
  int *q = a - 1;
  (void)q;
  return 0;
}
