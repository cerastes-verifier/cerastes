// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: an alias of an address-taken owner is read in a guard only
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int main(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  w->peek = q;
  struct hdr **pw = &w;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0)
  CERASTES_INVARIANT(*pw == NULL || (*pw)->n == 1 || q == NULL || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(w->x);
  free(w);
  if (pw == NULL) {
    return 1;
  }
  return 0;
}
