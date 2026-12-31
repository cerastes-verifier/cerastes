// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_global_owner.c
// Pins: 0087 item 7: the claimed block is freed before the loop
// Pre-registered from record 0087 item 7: permission at the clause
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
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(gw == NULL || gw->n == 0 || q == NULL || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(gw->x);
  free(gw);
  gw = NULL;
  return 0;
}
