// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_alias_after.c
// Pins: 0087 item 7: the alias atom stands first and the loop allocates the member, so one held block is claimed twice
// The owner's own site is ordered first, so the alias atom is read framed; the pair is reported at the end of an iteration
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
int main(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*pv == NULL || (*pv)->data == NULL || cerastes_owns_block((*pv)->data))
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
      v->n = 1;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
