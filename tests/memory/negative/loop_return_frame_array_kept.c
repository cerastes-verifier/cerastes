// expect: error lifetime @ L34
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_array_structs.c
// Pins: a callee keeps a member of an element of the array, which belongs to a block that encloses the loop, just before the `return` inside the loop: that return's scope exit reports `lifetime`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, lifetime, at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct pt {
  int x;
  int y;
};

void dispose(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 4)
{
  (void)q;
  {
    struct pt a[2];
    a[0].x = 0;
    a[0].y = 0;
    a[1].x = 0;
    a[1].y = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n)
    CERASTES_DECREASES(n - i)
    while (i < n) {
      if (i == 2) {
        dispose(&a[1].y);
        return 1;  // <- here
      }
      i++;
    }
    if (a[0].x != 0) {
      return 0;
    }
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) {
    if (j == 4) {
      return 4;
    }
    j++;
  }
  return 0;
}
