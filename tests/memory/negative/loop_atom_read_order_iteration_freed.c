// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_order.c
// Pins: 0087 item 7: false at the end of an iteration only: the body frees `q`, and the guard reads the cell that a later atom gives
// (asked for by the mutation lane: no other wrong program needs the row at the end of the body)
// Expected from record 0087 item 7 and the page: permission at the clause, for the read of `w->n` that only a later atom gives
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
  CERASTES_INVARIANT(w != NULL && w->n == 1)
  CERASTES_INVARIANT(((i > 0 && w->n == 0) || q == NULL || cerastes_owns_block(q)) && cerastes_owns_block(w))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0) {
      free(q);
    }
    i = i + 1;
  }
  free(w);
  return 0;
}
