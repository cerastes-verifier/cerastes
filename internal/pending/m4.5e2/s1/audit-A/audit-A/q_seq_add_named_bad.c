#include <cerastes.h>
int f(void)
{
  int a[2] = {0, 0};
  return *(a + 1) + (a[1] = 5);
}
