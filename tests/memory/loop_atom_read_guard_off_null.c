// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the earlier guard of the atom is true, so the cell behind it is not asked for
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct hdr *w = NULL;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT((w == NULL || w->n == 0 || q == NULL || cerastes_owns_block(q)) && (w == NULL || cerastes_owns_block(w)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(w);
  return 0;
}
