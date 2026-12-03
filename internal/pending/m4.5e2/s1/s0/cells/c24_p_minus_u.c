#include <stddef.h>

int f(int *p, unsigned u)
{
  return *(p - u);
}
