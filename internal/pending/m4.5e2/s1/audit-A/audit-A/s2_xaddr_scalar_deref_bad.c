#include <cerastes.h>
int f(void)
{
  int x = 1;
  int y = 2;
  (void)y;
  return *(&x + 1);
}
