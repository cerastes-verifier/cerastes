// expect: error permission @ L28
// c-only: C++ reports the error at the loop's first annotation, where a loop's position begins there (loop_atom_read_dangling_owner_cpp.cpp)
// twin: tests/memory/loop_atom_read_two_atom_owner.c
// Pins: 0087 item 7: the same with a second clause that reads the freed owner (audit R, S1)
// Pre-registered from record 0087 item 7 (the owner's site moves first) and the loop's owner rows: permission at the loop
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
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(w);
    return 0;
  }
  free(w);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || cerastes_owns_block(t))
  CERASTES_INVARIANT(w == NULL || w->n >= 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(t->x);
  free(t);
  if (pw == NULL) {
    return 1;
  }
  return 0;
}
