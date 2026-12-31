// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: a loop over a `const` int that writes a global, then a call that keeps a share of the `const`: the value rows and the liveness row of the `const` hold at the loop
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < N) {
    M = i;
    i++;
  }
  keep_slot(&N);
  return M - M;
}
