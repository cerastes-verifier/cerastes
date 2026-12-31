// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_order.c
// Pins: 0087 item 7: a right program that is refused at the end of an iteration only: at the entry an earlier guard of the atom skips the cell that a later atom gives (What is lost)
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
  int seen = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(((seen == 1 && w->n == 7) || q == NULL || cerastes_owns_block(q)) && cerastes_owns_block(w))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    seen = 1;
    i = i + 1;
  }
  free(q);
  free(w);
  if (seen > 1) {
    return 1;
  }
  return 0;
}
