// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_array_structs.c
// Pins: a `return` inside a loop hands back the address of a member of a STRUCTURE local of the loop's body, whose lifetime ends at that `return`: `permission`, because the landing exhales the structure's cells before the `ensures` asks for `*r`. This is what catches a lowering that drops a structure local's scope-exit `exhale` at a `return` inside a loop, which no lint rule reads
// Pre-registered from record 0038 "Amended by S12" item 7a and Audit L's row 4 (three shapes: a scalar, a structure, a local of the function's level), before this file's first run: one error, permission, at the marked line
#include <cerastes.h>
#include <stddef.h>

struct pt {
  int x;
  int y;
};

int *probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct pt s = {0, 0};
    if (i == 1) {
      int *p = &s.x;
      return p;  // <- here
    }
    i++;
  }
  return NULL;
}
