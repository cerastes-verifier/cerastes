#include <cerastes.h>
int f(void)
{
  int *q;
  int *s;
  {
    int a[3] = {1, 2, 3};
    q = a + 1;
    s = a;
  }
  return q < s;
}
