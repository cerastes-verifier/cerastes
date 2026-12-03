#include <cerastes.h>
int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  int a[2] = {0, 0};
  return *(a + i) + (a[i] = 5);
}
