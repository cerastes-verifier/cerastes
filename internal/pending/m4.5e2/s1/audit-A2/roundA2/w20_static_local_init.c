#include <cerastes.h>
int ga[4];
int f(void)
{
  static int *sp = ga + 2;
  return sp == ga;
}
