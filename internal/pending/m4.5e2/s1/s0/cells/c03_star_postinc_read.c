#include <stddef.h>

int f(int *p)
{
  *p++ = *p;
  return 0;
}
