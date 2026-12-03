#include <stddef.h>

int *f(void)
{
  int a[3] = {1, 2, 3};
  return &a[0] + 1;
}
