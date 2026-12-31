// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: an owns_block atom that reads through a pointer to the address-taken owner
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
  CERASTES_INVARIANT(*pw == NULL || (*pw)->peek == NULL || cerastes_owns_block((*pw)->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  if (*pw != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
