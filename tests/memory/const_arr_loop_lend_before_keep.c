// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: a loop whose body lends a `const` element and gets the share back, then a call that keeps it: the rows hold before the loop and at the end of its body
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

// Reads the cell and gives the share back.
int read_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_reads(*x) && r == *x)
{
  return *x;
}

static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    (void)read_slot(&K[1]);
    i++;
  }
  keep_slot(&K[1]);
  return 0;
}
