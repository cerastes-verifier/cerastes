#include <cerastes.h>
int f(void)
{
  int a[5] = {10, 20, 30, 40, 50};
  int *p = a + 2;
  long long m = -9223372036854775807LL - 1;
  int *q = p - m;
  (void)q;
  return 0;
}
