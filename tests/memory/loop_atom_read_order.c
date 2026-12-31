// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the atom that gives the guard its cell is written first (the way out); the structure has an owning member, so its owns_block gives its cells
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct hdr *w = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  w->n = 1;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns_block(w) && (w->n == 0 || q == NULL || cerastes_owns_block(q)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(w);
  return 0;
}
