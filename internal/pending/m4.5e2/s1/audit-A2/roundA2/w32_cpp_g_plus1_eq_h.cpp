#include <cerastes.h>
int g;
int h;
int f(void)
{
  int *e = &g + 1;
  return e == &h;
}
