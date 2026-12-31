// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the guard reads through an owning member of a local structure
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
struct A { struct hdr *b CERASTES_OWNING; };
int main(void)
{
  struct A a = {0};
  a.b = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (a.b == NULL) {
    return 0;
  }
  a.b->n = 1;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL || a.b->n == 0 || q == NULL || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(a.b->x);
  free(a.b);
  return 0;
}
