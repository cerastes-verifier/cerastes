// Source of literal_void.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): a `void` function that holds a string literal and returns inside a loop.
// The text is the emitter's own (record 0038, Amended by S12; `cerastes verify --std=c++20 --keep-vpr` of this file from the repository root, run by the build of S12's lowering),
// copied unedited.
#include <cerastes.h>
void probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  const char *s = "abc";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (s[0] == 'a' && i == 2) {
      return;
    }
    i++;
  }
}
