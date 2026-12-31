// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_block_after_block.c
// Pins: 0087 item 7: a right program that is refused: an owns atom reads a cell of an owns_block written before it (What is lost)
// Pre-registered from record 0087 item 7: permission at the clause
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
  CERASTES_INVARIANT(u->peek == NULL || cerastes_owns(*u->peek))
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
