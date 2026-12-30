// CH2O, p.31 (2.5.8), p.102: defined: p < a + 4 within one array. Note: the body stores 1 in the place of `*p += 1` (the values are not the point)
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int a[4] = {0, 1, 2, 3};
  int *p = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && p == a + i)
  CERASTES_DECREASES(4 - i)
  while (p < a + 4) {
    *p = 1;
    p += 1;
    i += 1;
  }
  return 0;
}
