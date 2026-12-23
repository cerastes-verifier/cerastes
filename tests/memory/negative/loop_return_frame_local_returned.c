// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_array_structs.c
// Pins: a `return` inside a loop hands back the address of a local of the loop's body, whose lifetime ends at that `return`: `permission`, because the landing exhales the local's cell before the `ensures` asks for `*r`. This is the only test that would verify if the lowering dropped that `exhale` at a `return` inside a loop (no lint rule reads it)
// Pre-registered from the lint-owner's probe dangling.c (report 2, row 4), which gave `permission` at the `return`, before this file's first run: one error, permission, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int *probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int x = 0;
    if (i == 1) {
      int *p = &x;
      return p;  // <- here
    }
    i++;
  }
  return NULL;
}
