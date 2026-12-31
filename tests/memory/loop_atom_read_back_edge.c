// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the guard turns false in the body, which allocates the block the atom then claims
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  struct hdr **pw = &w;
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n != 0 || q == NULL)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || q == NULL || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (w != NULL && w->n == 0) {
      q = (int *)malloc(sizeof(int));
      if (q != NULL) {
        *q = 1;
      }
      w->n = 1;
    }
    i = i + 1;
  }
  free(q);
  if (*pw != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
