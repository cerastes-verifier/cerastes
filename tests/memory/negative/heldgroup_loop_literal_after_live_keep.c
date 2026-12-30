// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_without_keep.c
// Pins: 0087 item 5: a callee keeps the liveness share alone of a string literal, then a loop reads the literal: the two rows of its characters hold and the liveness row is the one that fails, `permission` at the loop (before: an internal error). The program is correct and is refused: `main` need not give the share back (questions 1925 (a) and 2207)
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the liveness share it is given.
void watch_char(const char *x)
    CERASTES_REQUIRES(cerastes_live(x));

int main(void)
{
  const char *s = "abc";
  watch_char(s + 1);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {  // <- here
    if (s[i] == 0) {
      break;
    }
    i++;
  }
  return 0;
}
