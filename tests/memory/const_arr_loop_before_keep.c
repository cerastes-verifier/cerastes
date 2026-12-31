// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: the loop over a `const` array and then a call that keeps a share of it: the rows the loop asks for hold, the keep comes after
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (K[i] == 3) {
      s += 1;
    }
    i++;
  }
  keep_slot(&K[1]);
  return s - s;
}
