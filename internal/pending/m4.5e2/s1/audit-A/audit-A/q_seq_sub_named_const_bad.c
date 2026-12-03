#include <cerastes.h>
int f(void)
{
  int a[3] = {0, 0, 0};
  int *e = a + 2;
  return *(e - 2) + (*(a + 0) = 5);
}
