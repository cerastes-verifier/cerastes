#include <stddef.h>

int f(int *p, int *r)
{
  r = p++;
  return r == p;
}
