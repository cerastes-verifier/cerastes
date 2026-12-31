#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }

int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, 2};
  int *x = s.a;
  int *y = s.b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(x < y || cerastes_forall(ng, w, 2)) // wrong: S(x < y) is false
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
  return w[0] * 0 + s.a[0] * 0 + s.b[0] * 0;
}
