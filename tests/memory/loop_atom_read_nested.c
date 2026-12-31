// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: an inner loop claims a block behind a range guard
#include <cerastes.h>
#include <stdlib.h>
void f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int *q = (int *)malloc(sizeof(int));
    if (q == NULL) {
      return;
    }
    *q = 0;
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(q))
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      j = j + 1;
    }
    free(q);
    i = i + 1;
  }
}
int main(void)
{
  int a[2] = {1, 0};
  f(a);
  return 0;
}
