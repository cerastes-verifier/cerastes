// H33: `!=` of a one-past pointer and the start of another array as a loop condition and under `!` and `?:`
#include <cerastes.h>
int main(void)
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  int *p = a + 2;
  int *e = b;
  int n = 0;
  CERASTES_INVARIANT(n == 0)
  CERASTES_DECREASES(1 - n)
  while (p != e) {
    break;
  }
  int r = !(p == e) ? 1 : 0;
  int t = (p == e) ? 1 : 0;
  CERASTES_CHECK(r == 1 && t == 0);
  return n;
}
