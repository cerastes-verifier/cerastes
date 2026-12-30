// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_without_keep.c
// Pins: 0087 item 5, two equal literals compared: their blocks may be one, a callee keeps the liveness share alone of one, then the loop reads the other: each literal's own rows hold and the row that joins the two liveness rows, asking for both shares together as the invariant does, fails, `permission` at the loop, and it alone (without it the invariant failed as an internal error). The program is correct and is refused: `main` need not give the share back (questions 1925 (a) and 2207)
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the liveness share it is given.
void watch_char(const char *x)
    CERASTES_REQUIRES(cerastes_live(x));

int main(void)
{
  const char *a = "abc";
  const char *b = "abc";
  int i = 0;
  int t = 0;
  if (a == b)
  {
    watch_char(a);
    CERASTES_INVARIANT(0 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4) {  // <- here
      t = b[0];
      i++;
    }
  }
  return t - t;
}
