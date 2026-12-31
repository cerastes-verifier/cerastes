// expect: error permission @ L29
// c-only: C++ reports the error at the loop's first annotation, where a loop's position begins there (loop_atom_read_dangling_global_cpp.cpp)
// twin: tests/memory/loop_atom_read_null_owner.c
// Pins: 0087 item 7: a global owner is freed before the loop and read by an atom (audit R, S1)
// Pre-registered from record 0087 item 7 (the owner's site moves first) and the loop's owner rows: permission at the loop
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
struct hdr *gw CERASTES_OWNING;
int main(void)
{
  gw = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (gw == NULL) {
    return 0;
  }
  gw->n = 1;
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(gw->x);
    free(gw);
    gw = NULL;
    return 0;
  }
  free(gw);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(gw == NULL || gw->n == 0 || cerastes_owns_block(t))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (gw != NULL) {
      i = i + 0;
    }
    i = i + 1;
  }
  free(t->x);
  free(t);
  gw = NULL;
  return 0;
}
