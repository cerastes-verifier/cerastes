#include <cerastes.h>
int g(void) { return 1; }
int f(void)
{
  return (g + 1) == g;
}
