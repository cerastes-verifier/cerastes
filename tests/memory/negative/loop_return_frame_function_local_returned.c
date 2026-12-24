// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_array_structs.c
// Pins: a `return` inside a loop hands back the address of a local of the FUNCTION's own level, outside the loop: `permission`, because the landing ends the lifetime of every block open at the `return`, the function's own included. This is what catches a lowering that stops at the loop's blocks and drops the function-level `exhale`, which no lint rule reads
// Pre-registered from record 0038 "Amended by S12" item 7a and Audit L's row 4 (three shapes: a scalar, a structure, a local of the function's level), before this file's first run: one error, permission, at the marked line
#include <cerastes.h>
#include <stddef.h>

int *probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 1) {
      int *p = &x;
      return p;  // <- here
    }
    i++;
  }
  return NULL;
}
