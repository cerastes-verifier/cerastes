#include <cerastes.h>
int f(void)
{
  int a[3] = {1, 2, 3};
  int *c = &a[0];
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a[i] && 0 <= i && i < 3)
  CERASTES_DECREASES(3 - i)
  while (i < 2) {
    *c = 1;
    i++;
    c = &a[i];
  }
  return 0;
}
