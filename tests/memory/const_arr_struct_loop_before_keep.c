// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: a loop over a `const` array of structures, then a call that keeps a share of one member: the rows of the member leaves hold at the loop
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

struct P {
  int a;
  int b;
};

static const struct P T_[2] = {{1, 2}, {3, 4}};

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && 0 <= s && s <= 1)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    if (T_[i].b == 4) {
      s = 1;
    }
    i++;
  }
  keep_slot(&T_[1].a);
  return s;
}
