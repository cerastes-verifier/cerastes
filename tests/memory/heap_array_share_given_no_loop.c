// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19, "Amended by S11", 19c: the loop-free form of the false alarm pinned in heap_array_loop_share_given_false_alarm.c: a share of slot 0 of a counted block is given to a callee (`requires(cerastes_reads(*p))`, no `ensures`) and another slot is then written: verifies
// Pre-registered from S11 table T-C (build/s11/s1/tc-report.md), before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void keep(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 1;
  keep(p);
  p[1] = 2;
  abort();
  return 0;
}
