#include <cerastes.h>

void vadd(int *p)
{
  (void)((void *)p + 1);
}

long vdiff(int *p, int *q)
{
  return (void *)p - (void *)q;
}

int vlt(int *p, int *q)
{
  return (void *)p < (void *)q;
}
