#include <cerastes.h>
int ga[4];
int *f(void)
{
  int *q = &ga[3] + 2;
  return q;
}
