#include <cerastes.h>
int f(void)
{
  static int sa[3];
  int *q = sa + 3;
  return *q;
}
