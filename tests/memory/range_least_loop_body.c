// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3: the lend and the keeping call stand in a loop body whose loop holds no place of the range (the block is allocated in the body and the path ends in `abort`)
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void in_loop_body(int rounds)
    CERASTES_REQUIRES(rounds > 0)
{
  CERASTES_INVARIANT(0 <= rounds) CERASTES_DECREASES(rounds)
  while (rounds > 0) {
    int count = 3;
    int *h = (int *)malloc(count * sizeof(int));
    if (h == NULL) {
      abort();
    }
    h[0] = 1;
    h[1] = 2;
    h[2] = 3;
    keep_slot(&h[1]);
    keep_slot(&h[1]);
    int r = peek(h, 3);
    CERASTES_CHECK(r == 1);
    (void)r;
    abort();
  }
}
