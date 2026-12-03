#include <stddef.h>

int f(void)
{
  int a[3] = {1, 2, 3};
  if (a + 1) {
    return a[0];
  }
  return 0;
}
