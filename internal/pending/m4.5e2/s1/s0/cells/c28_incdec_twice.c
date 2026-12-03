#include <stddef.h>

int f(int *p)
{
  p = p++;
  return p == 0;
}
