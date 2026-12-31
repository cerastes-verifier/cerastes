// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the owner of an atom whose address is taken moves first; the atom of a second structure stays right
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  w->n = 1;
  struct hdr **pw = &w;
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(w->x);
    free(w);
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || cerastes_owns_block(t))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(t->x);
  free(t);
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  if (pw == NULL) {
    return 1;
  }
  return 0;
}
