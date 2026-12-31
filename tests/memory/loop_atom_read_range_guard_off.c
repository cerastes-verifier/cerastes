// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: a guard read from a range is true, so the atom behind it asks for nothing
#include <cerastes.h>
#include <stdlib.h>
int f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2))
{
  (void)a;
  int x = 0;
  int *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 1 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return *q;
}
int main(void)
{
  int a[2] = {1, 0};
  return f(a);
}
