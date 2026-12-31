// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_global_guard.c
// Pins: 0087 item 7: the claimed block is freed before the loop
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
struct G { int flag; };
struct G g;
void f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.flag == 1)
    CERASTES_ENSURES(cerastes_owns(g))
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(g.flag == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
}
int main(void)
{
  g.flag = 1;
  f();
  return 0;
}
