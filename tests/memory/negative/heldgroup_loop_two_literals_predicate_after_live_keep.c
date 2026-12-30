// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_without_keep.c
// Pins: 0087 item 5, two equal literals in a file that has a predicate over `cerastes_owns_block` in a contract: the lowering compares the two pointers itself, so their blocks may be one though the program compares nothing; a callee keeps the liveness share alone of one, then the loop reads the other: `permission` at the loop, and it alone (where the two blocks are one only the row that joins the two liveness rows fails; without it the invariant failed there as an internal error). The program is correct and is refused: `main` need not give the share back (questions 1925 (a) and 2207)
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the liveness share it is given.
void watch_char(const char *x)
    CERASTES_REQUIRES(cerastes_live(x));

CERASTES_PREDICATE bool whole_block(int *p)
{
  return cerastes_owns_block(p);
}

// Never called: its contract is what brings the predicate into the program.
void keep_block(int *p)
    CERASTES_REQUIRES(whole_block(p))
    CERASTES_ENSURES(whole_block(p))
{
  (void)p;
}

int main(void)
{
  const char *a = "abc";
  const char *b = "abc";
  watch_char(a);
  int i = 0;
  int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {  // <- here
    t = b[0];
    i++;
  }
  return t - t;
}
