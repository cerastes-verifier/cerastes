// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_guard_off_null.c
// Pins: 0087 item 7: the left side of the guard is false, so the freed block is claimed
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct hdr *w = NULL;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(((w != NULL && w->n == 0) || q == NULL || cerastes_owns_block(q)) && (w == NULL || cerastes_owns_block(w)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(w);
  return 0;
}
