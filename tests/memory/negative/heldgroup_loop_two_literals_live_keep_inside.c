// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_without_keep.c
// Pins: 0087 item 5, two literals held: the callee in the loop body keeps the liveness share alone of the first, and the body reads the second: the iteration ends without it, `permission` at the end of the body, and it alone. The program is correct and is refused: `main` need not give the share back (questions 1925 (a) and 2207)
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the liveness share it is given.
void watch_char(const char *x)
    CERASTES_REQUIRES(cerastes_live(x));

int main(void)
{
  const char *a = "abc";
  const char *b = "xbc";
  int i = 0;
  int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    t = b[0];
    watch_char(a);
    i++;
  }  // <- here
  return t - t;
}
