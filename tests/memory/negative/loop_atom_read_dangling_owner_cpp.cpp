// expect: error permission @ L24
// mode: c++20
// twin: tests/memory/loop_atom_read_two_atom_owner.c
// Pins: 0087 item 7: dangling_owner in C++20: a loop's position in C++ begins at its first annotation, so the same error stands there
// The base reports dangling_owner the same way: at the `while` in C23, at the first annotation in C++20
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
