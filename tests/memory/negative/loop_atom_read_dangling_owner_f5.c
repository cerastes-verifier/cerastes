// expect: error permission @ L28
// c-only: C++ reports the error at the loop's first annotation, where a loop's position begins there (loop_atom_read_dangling_global_cpp.cpp)
// twin: tests/memory/loop_atom_read_null_owner.c
// Pins: 0087 item 7: the same beside a written owns_block of the freed owner's member (audit R, S1)
// Pre-registered from record 0087 item 7 (the owner's site moves first) and the loop's owner rows: permission at the loop
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
int main(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  v->n = 1;
  struct buf **pv = &v;
  struct buf *t = (struct buf *)calloc(1, sizeof(struct buf));
  if (t == NULL) {
    free(v);
    return 0;
  }
  free(v);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_INVARIANT(v == NULL || v->n == 0 || cerastes_owns_block(t))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(t->data);
  free(t);
  if (pv == NULL) {
    return 1;
  }
  return 0;
}
