// Source of locals.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): at a `return` inside a loop a structure local, a scalar cell and an array of scalars are alive,
// each must be exhaled in that landing; the structure of a `switch`'s braced case left by its `break` is not, so a later case's `return` asks for nothing of it.
// The text is the emitter's own (record 0038, Amended by S12; `cerastes verify --std=c23 --keep-vpr` of this file from the repository root, run by the build of S12's lowering),
// copied unedited.
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n, int k)
    CERASTES_REQUIRES(0 <= n && n <= 3 && 0 <= k && k <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct pt s = {1, 2};
    int x = 1;
    int a[2] = {1, 1};
    int *p = &x;
    switch (k) {
    case 0: {
      struct pt t = {1, 2};
      if (t.x == k) {
        return 2;
      }
      break;
    }
    case 1:
      if (s.x == 1) {
        return s.x + *p - a[0];
      }
      break;
    case 2:
      return 3;
    default:
      break;
    }
    i++;
  }
  return 0;
}
