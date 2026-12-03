#include <cerastes.h>
int ga[4];
int f(void)
{
  int *q = ga + 2;
  return q != 0;
}
