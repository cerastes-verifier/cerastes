// F18 (iii-a): a pointer local that the loop reassigns, then *pk and pk[i] in the body.
#include <cerastes.h>
int f(void)
{
  int a[3] = {1, 2, 3};
  int *pk = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    pk = &a[0];
    s = *pk;
    s = pk[i];
    i++;
  }
  return s - s;
}
