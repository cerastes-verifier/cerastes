// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the pointer of the atom is read through a global owner
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
struct hdr *gw CERASTES_OWNING;
int main(void)
{
  gw = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (gw == NULL) {
    return 0;
  }
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  gw->peek = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(gw == NULL || gw->peek == NULL || cerastes_owns_block(gw->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(gw->x);
  free(gw);
  gw = NULL;
  return 0;
}
