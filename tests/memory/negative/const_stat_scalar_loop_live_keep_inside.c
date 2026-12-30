// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_loop_before_keep.c
// Pins: 0087 item 5: the callee in the loop body keeps the liveness share alone of a `const` int: the iteration ends without it, `permission` at the end of the body (before: an internal error). The program is correct and is refused: `main` need not give the share back (questions 1925 (a) and 2207)
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the liveness share it is given.
void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

static const int N = 4;

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    watch(&N);
    i++;
  }  // <- here
  return 0;
}
