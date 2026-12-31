// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_arr_loop_other_array_before_keep.c
// Pins: 0087 item 5: a callee keeps a share of a `const` array, then a loop that only writes another array: the group is asked for at every loop that touches memory, `permission` at the loop (before: an internal error). The program is correct and is refused: `main` need not give the share back, and the loop asks for it (record 0087 item 5, questions 1925 (a) and 2207)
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
  keep_slot(&K[1]);
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {  // <- here
    a[i] = i;
    i++;
  }
  return a[0] - a[0];
}
