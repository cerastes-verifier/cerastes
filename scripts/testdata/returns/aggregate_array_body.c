// Source of aggregate_array_body.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): a `void` function with an array of structures at its own level, in scope at the `return` and at the fall-through.
// The text is the base emitter's (main at 8ad68eb3, `cerastes verify --std=c++20 --keep-vpr` of this file from the repository root), moved into the landing shape by the script
// internal/pending/s12/planning/tools/move_ret.py: S12's Commit 1 replaces it with the emitter's own output.
#include <cerastes.h>
struct pt { int x; int y; };
void probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  struct pt a[2];
  a[0].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 2) {
      return;
    }
    i++;
  }
}
