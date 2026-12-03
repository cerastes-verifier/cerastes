#include <cerastes.h>
int ga[4];
int *f(void)
{
  int *q = ga - 1;
  return q;
}
