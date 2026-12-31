// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_nested.c
// Pins: 0087 item 7: the inner loop claims a block that the outer body has freed
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
void f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int *q = (int *)malloc(sizeof(int));
    if (q == NULL) {
      return;
    }
    *q = 0;
    free(q);
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(q))
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      j = j + 1;
    }
    free(q);
    i = i + 1;
  }
}
int main(void)
{
  int a[2] = {1, 0};
  f(a);
  return 0;
}
