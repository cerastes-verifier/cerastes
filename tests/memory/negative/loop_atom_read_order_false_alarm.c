// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_order.c
// Pins: 0087 item 7: a right program that is refused: the guard reads the cell that a later atom gives (What is lost)
// Pre-registered from record 0087 item 7: permission at the clause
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
  CERASTES_INVARIANT((w->n == 0 || q == NULL || cerastes_owns_block(q)) && cerastes_owns_block(w))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(w);
  return 0;
}
