#include <cerastes.h>
int f(void)
{
  int x = 1;
  int *q = &x + 2;
  (void)q;
  return 0;
}
