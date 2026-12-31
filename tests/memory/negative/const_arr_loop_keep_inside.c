// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/const_arr_loop_lend_before_keep.c
// Pins: 0087 item 5: the callee in the loop body keeps a share of a `const` array: the iteration ends without it, `permission` at the end of the body (before: an internal error). The program is correct and is refused: `main` need not give the share back, and the loop asks for it (record 0087 item 5, questions 1925 (a) and 2207)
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

static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    keep_slot(&K[1]);
    i++;
  }  // <- here
  return 0;
}
