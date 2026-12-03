#include <cerastes.h>
int f(void)
{
  int a[2] = {0, 0};
  int *q = a + 1;
  return *(q - 1) + (a[0] = 5);
}
