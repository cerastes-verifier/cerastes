// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_arr_loop_holder_without_keep.c
// Pins: 0087 item 5: in a function that is not `main`, a callee keeps a share of a `const` array and a loop reads the array: `permission` at the loop (before: an internal error). The function could not give the share back at its `return` either; the loop is the first line reported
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

static const int t[4] = {1, 2, 3, 4};

int f(void)
{
  int s = 0;
  keep_slot(&t[1]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {  // <- here
    if (t[i] == 3) {
      s += 1;
    }
    i++;
  }
  return s;
}
