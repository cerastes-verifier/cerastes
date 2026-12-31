#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  int a[2] = {1, 0};
  int x = 0;
  int *p = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(p))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return *p;
}
