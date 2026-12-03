#include <cerastes.h>
int g;
int *f(void)
{
  int *e = &g + 2;
  return e;
}
