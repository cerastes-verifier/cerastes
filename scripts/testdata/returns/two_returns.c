// Source of two_returns.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): three returns in two loops, a block site under a guard and a struct local whose scope each `return` leaves.
// The text is the base emitter's (main at 8ad68eb3, `cerastes verify --std=c++20 --keep-vpr` of this file from the repository root), moved into the landing shape by the script
// internal/pending/s12/planning/tools/move_ret.py: S12's Commit 1 replaces it with the emitter's own output.
#include <cerastes.h>
struct s { int a[4]; int n; };
int probe(int *b, int c, int n)
    CERASTES_REQUIRES(0 <= n && n <= 10 && (c == 0 || cerastes_owns_block(b)))
    CERASTES_ENSURES(r, (c == 0 || cerastes_owns_block(b)) && 0 <= r && r <= 10)
{
  (void)b;
  struct s v = {{0, 0, 0, 0}, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 2) {
      return 2;
    }
    if (i == 5) {
      return v.n + 5;
    }
    i++;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) {
    if (j == 3) {
      return 3;
    }
    j++;
  }
  return 0;
}
