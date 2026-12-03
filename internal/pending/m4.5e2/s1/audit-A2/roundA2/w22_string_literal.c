#include <cerastes.h>
int f(void)
{
  const char *s = "abc" + 1;
  return s != 0;
}
