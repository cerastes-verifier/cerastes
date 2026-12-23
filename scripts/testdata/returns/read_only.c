// Source of read_only.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): a function that holds a `const` global array and returns a value inside a loop.
// The text is the base emitter's (main at 8ad68eb3, `cerastes verify --std=c++20 --keep-vpr` of this file from the repository root), moved into the landing shape by the script
// internal/pending/s12/planning/tools/move_ret.py: S12's Commit 1 replaces it with the emitter's own output.
static const int table[3] = {1, 2, 3};
#include <cerastes.h>
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (table[0] == 1 && i == 2) {
      return 1;
    }
    i++;
  }
  return 0;
}
