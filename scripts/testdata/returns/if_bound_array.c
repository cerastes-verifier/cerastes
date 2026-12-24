// Source of if_bound_array.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a; question 1117): the `return` stands in the `if` that binds an array of structures, inside the loop: the landing's lifetime rows stand outside that `if`, and its one jump stands in it, after the binding.
// The text is the emitter's own (record 0038, Amended by S12; `cerastes verify --std=c23 --keep-vpr` of this file from the repository root, run by the build of S12's lowering),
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
    if (i == 2) {
      struct pt a[2];
      a[0].x = 2;
      return a[0].x;
    }
    i++;
  }
}
