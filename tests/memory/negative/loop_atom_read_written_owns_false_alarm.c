// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_owner_guard.c
// Pins: 0087 item 7: a right program that is refused: an owns atom is read before every block site, so its guard cannot read an owner cell; the way out is owns_block
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  w->n = 1;
  struct hdr **pw = &w;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w != NULL && w->n == 1)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || q == NULL || cerastes_owns(*q))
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
