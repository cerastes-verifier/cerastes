#include <cerastes.h>
#include <stddef.h>
int f(int *p)
    CERASTES_REQUIRES(p == NULL)
{
  int *q = p + 0;
  return q == NULL;
}
