// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_member_adr_range.c
// Pins: 0087 item 7: the member of the address-taken owner is freed before the loop
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
void f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return;
  }
  struct buf **pv = &v;
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  free(v->data);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (*pv != NULL) {
    free(v);
  }
}
int main(void)
{
  int a[2] = {1, 0};
  f(a);
  return 0;
}
