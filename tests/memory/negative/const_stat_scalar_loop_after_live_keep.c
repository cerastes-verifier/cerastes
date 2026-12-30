// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_loop_before_keep.c
// Pins: 0087 item 5: a callee keeps the liveness share alone of a `const` int, then a loop reads it: the value rows hold and the liveness row is the one that fails, `permission` at the loop (before: an internal error). The program is correct and is refused: `main` need not give the share back (questions 1925 (a) and 2207)
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the liveness share it is given.
void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

static int M = 0;
static const int N = 4;

int main(void)
{
  watch(&N);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < N) {  // <- here
    M = i;
    i++;
  }
  return M - M;
}
