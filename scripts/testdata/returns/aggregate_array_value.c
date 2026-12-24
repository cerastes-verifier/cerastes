// Source of aggregate_array_value.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): a function returning a value, with an array of structures that is in scope at one `return` and out of scope at another.
// The text is the emitter's own (record 0038, Amended by S12; `cerastes verify --std=c++20 --keep-vpr` of this file from the repository root, run by the build of S12's lowering),
// copied unedited.
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    {
      struct pt a[2];
      a[0].x = 0;
      if (i == 1) {
        return 1;
      }
    }
    if (i == 2) {
      return 2;
    }
    i++;
  }
  return 0;
}
