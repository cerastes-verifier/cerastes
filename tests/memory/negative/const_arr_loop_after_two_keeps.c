// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/const_arr_loop_without_keep.c
// Pins: 0087 item 5: two calls keep shares of one element of a `const` array, then a loop reads the array: `permission` at the loop (before: an internal error). The program is correct and is refused: `main` need not give the share back, and the loop asks for it (record 0087 item 5, questions 1925 (a) and 2207)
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
  int s = 0;
  keep_slot(&K[1]);
  keep_slot(&K[1]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {  // <- here
    if (K[i] == 3) {
      s += 1;
    }
    i++;
  }
  return s - s;
}
