// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: a guard that reads a range element is itself behind a guard
#include <cerastes.h>
#include <stdlib.h>
void f(int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && n == 2 && a[1] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  (void)n;
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && n == 2)
  CERASTES_INVARIANT(n == 0 || a[n - 1] == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
}
int main(void)
{
  int a[2] = {0, 1};
  f(a, 2);
  return 0;
}
