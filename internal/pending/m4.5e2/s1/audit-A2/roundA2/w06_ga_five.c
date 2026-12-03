#include <cerastes.h>
int ga[4];
int *f(void)
{
  int *q = ga + 5;
  return q;
}
