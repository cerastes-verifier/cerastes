// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_without_keep.c
// Pins: 0087 item 5: the callee in the loop body keeps a share of a string literal: the iteration ends without it, `permission` at the end of the body (before: an internal error). The program is correct and is refused: `main` need not give the share back (questions 1925 (a) and 2207)
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Keeps a share of the character it is lent and gives the liveness cell back.
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int main(void)
{
  const char *s = "abc";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    keep_char(s + 1);
    i++;
  }  // <- here
  return 0;
}
