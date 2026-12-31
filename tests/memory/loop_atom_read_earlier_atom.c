// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: a guard reads the cell that an earlier atom of the invariant gives
#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  int *q = (int *)malloc(sizeof(int));
  int *r = (int *)malloc(sizeof(int));
  if (q == NULL || r == NULL) {
    free(q);
    free(r);
    return 0;
  }
  *q = 1;
  *r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(*q) && *q == 1 && (*q == 0 || cerastes_owns_block(r)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(r);
  return 0;
}
