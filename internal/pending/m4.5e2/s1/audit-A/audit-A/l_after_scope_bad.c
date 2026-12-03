#include <cerastes.h>
int f(void)
{
  int *q;
  {
    int a[3] = {1, 2, 3};
    q = a + 1;
  }
  int *r = q + 1;
  (void)r;
  return 0;
}
