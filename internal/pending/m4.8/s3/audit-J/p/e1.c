#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int main(void)
{
  int w[3] = {1, 2, 3};
  const int *p = NULL;
  const int *q = NULL;
  {
    struct S s = {{1, 2, 3}, {4, 5, 6}};
    p = s.b;
    q = s.a;
    w[1] = s.a[0];
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && w[1] == 1)
  CERASTES_INVARIANT(!(p < q) || cerastes_forall(nn, w, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
  return w[0] * 0;
}
