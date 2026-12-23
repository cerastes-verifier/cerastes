// Source of aggregate_array_if_block.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): an array of structures in an `if` block of a loop, every `return` after it inside the loop, none after the loop (Audit L, F1).
// The text is the emitter's own (record 0038, Amended by S12; `cerastes verify --std=c++20 --keep-vpr` of this file from the repository root, run by the build of S12's lowering),
// copied unedited.
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i < 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int v = 0;
    if (i >= 0) {
      struct pt a[2];
      a[0].x = 2;
      v = a[0].x;
    }
    if (i == 2) {
      return v;
    }
    i++;
  }
}
