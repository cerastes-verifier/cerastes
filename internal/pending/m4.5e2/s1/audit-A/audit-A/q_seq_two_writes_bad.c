#include <cerastes.h>
int f(void)
{
  int a[2] = {0, 0};
  int *q = a + 1;
  int x = (*(q - 1) = 1) + (a[0] = 2);
  return x;
}
