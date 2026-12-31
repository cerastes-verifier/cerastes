// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_loop_before_keep.c
// Pins: 0087 item 5: a callee keeps a share of a `const` int, then a loop that reads it and writes a global: `permission` at the loop (before: an internal error). The program is correct and is refused: `main` need not give the share back, and the loop asks for it (record 0087 item 5, questions 1925 (a) and 2207)
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Keeps a share of the cell it is lent and gives the liveness cell back.
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

static int M = 0;
static const int N = 4;

int main(void)
{
  keep_slot(&N);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < N) {  // <- here
    M = i;
    i++;
  }
  return M - M;
}
