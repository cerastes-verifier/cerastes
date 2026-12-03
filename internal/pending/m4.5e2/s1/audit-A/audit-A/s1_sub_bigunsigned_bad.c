#include <cerastes.h>
int f(void)
{
  int a[5] = {10, 20, 30, 40, 50};
  int *p = a + 2;
  unsigned u = 4294967295u;
  int *q = p - u;
  (void)q;
  return 0;
}
