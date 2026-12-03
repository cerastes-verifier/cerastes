#include <stddef.h>

int f(int *p)
{
  int *q = p;
  return *q++ + *q;
}
