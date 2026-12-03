#include <cerastes.h>
int f(void)
{
  int a[2] = {0, 0};
  int n = -1;
  return *(a - n) + (a[1] = 5);
}
