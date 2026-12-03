#include <cerastes.h>
int ga[4];
int *f(void)
{
  int *q = ga + (&ga[3] - ga);
  return q;
}
