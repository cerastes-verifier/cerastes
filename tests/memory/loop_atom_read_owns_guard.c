// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: an owns atom behind a range guard, written in the loop
#include <cerastes.h>
#include <stdlib.h>
void f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns(*q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *q = i;
    i = i + 1;
  }
  free(q);
}
int main(void)
{
  int a[2] = {1, 0};
  f(a);
  return 0;
}
