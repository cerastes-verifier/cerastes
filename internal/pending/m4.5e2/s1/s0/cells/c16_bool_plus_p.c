#include <stddef.h>
#include <stdbool.h>

int f(int *p, bool i)
{
  return *(i + p);
}
