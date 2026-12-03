#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  [[cerastes::owning(3)]] int *p = NULL;
  return p == NULL ? 0 : 1;
}
