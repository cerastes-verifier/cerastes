// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the way out for owns behind an owns_block: owns_block in place of owns
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int main(void)
{
  struct hdr *u = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (u == NULL) {
    return 0;
  }
  u->peek = (int *)calloc(1, sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns_block(u))
  CERASTES_INVARIANT(u->peek == NULL || cerastes_owns_block(u->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (u->peek != NULL) {
    free(u->peek);
  }
  free(u->x);
  free(u);
  return 0;
}
