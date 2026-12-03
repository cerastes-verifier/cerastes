#include <stddef.h>

int f(void)
{
  int a[4] = {1, 2, 3, 4};
  int *q = (a + 1) + 1;
  return q == &a[2];
}
