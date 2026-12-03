#include <stddef.h>

int f(int *p, char i)
{
  return *(i + p);
}
