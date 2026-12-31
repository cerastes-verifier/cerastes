#include <cerastes.h>
#include <stddef.h>
void f(void)
{
  int *p = NULL;
  {
    int y = 1;
    p = &y;
  }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_INVARIANT(p != NULL)
  CERASTES_DECREASES(1 - k)
  while (k < 1) {
    k = k + 1;
  }
}
