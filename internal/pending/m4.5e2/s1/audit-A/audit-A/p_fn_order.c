#include <cerastes.h>
int g(void) { return 1; }
int h(void) { return 2; }
int f(void)
{
  return g < h;
}
