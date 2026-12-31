// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_range_guard_off.c
// Pins: 0087 item 7: the guard is false, so the loop claims to own a local variable as an allocation
// Pre-registered from record 0087 item 7: permission at the clause
#include <cerastes.h>
#include <stdlib.h>
int f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2))
{
  (void)a;
  int x = 0;
  int *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return *q;
}
int main(void)
{
  int a[2] = {1, 0};
  return f(a);
}
