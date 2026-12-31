// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_two_owners.c
// Pins: 0087 item 7: the claimed member is freed before the loop
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    free(v);
    return 0;
  }
  w->n = 1;
  struct hdr **pw = &w;
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  free(v->data);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (*pv != NULL) {
    free(v);
  }
  if (*pw != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
