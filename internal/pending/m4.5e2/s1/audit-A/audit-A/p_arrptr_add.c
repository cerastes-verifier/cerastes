#include <cerastes.h>
int f(void)
{
  int a[3] = {1, 2, 3};
  int (*pa)[3] = &a;
  return (*(pa + 0))[1];
}
