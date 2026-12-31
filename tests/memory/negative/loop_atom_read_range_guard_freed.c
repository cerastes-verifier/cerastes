// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_range_guard.c
// Pins: 0087 item 7: the claim is on a block that is freed before the loop
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
void f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
}
int main(void)
{
  int a[2] = {1, 0};
  f(a);
  return 0;
}
