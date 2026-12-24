// Source of aggregate_array.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): a `void` function with an array of structures that is in scope at one `return` and out of scope at another.
// The text is the emitter's own (record 0038, Amended by S12; `cerastes verify --std=c++20 --keep-vpr` of this file from the repository root, run by the build of S12's lowering),
// copied unedited.
#include <cerastes.h>
struct pt { int x; int y; };
void probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    {
      struct pt a[2];
      a[0].x = 0;
      if (i == 1) {
        return;
      }
    }
    if (i == 2) {
      return;
    }
    i++;
  }
}
