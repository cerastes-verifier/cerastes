// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_two_owners_alias.c
// Pins: 0087 item 7: the claim through the second owner's alias is on a block freed before the loop
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int main(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  struct hdr *v CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (v == NULL) {
    free(w);
    return 0;
  }
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  v->peek = q;
  struct hdr **pw = &w;
  struct hdr **pv = &v;
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->n == 0)
  CERASTES_INVARIANT(*pv == NULL || (*pv)->peek == NULL || cerastes_owns_block((*pv)->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(w->x);
  free(w);
  free(v->x);
  free(v);
  if (pw == NULL || pv == NULL) {
    return 1;
  }
  return 0;
}
