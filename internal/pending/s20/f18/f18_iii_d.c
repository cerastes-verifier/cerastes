// F18 (iii-d): a pointer local that the loop reassigns, *pk and pk[i] read before the assignment in the body.
#include <cerastes.h>
int f(void)
{
  int a[3] = {1, 2, 3};
  int *pk = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pk == &a[0])
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s = *pk;
    s = pk[i];
    pk = &a[0];
    i++;
  }
  return s - s;
}
