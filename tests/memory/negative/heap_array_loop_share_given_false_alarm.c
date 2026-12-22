// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/heap_array_share_given_no_loop.c
// Pins: 0065 item 19, "Amended by S11", 19c (table T-C's third row): a FALSE ALARM on a correct program (fail closed): the range place of a loop takes every slot's amount from slot 0, so a share of slot 0 given to a callee before the loop lowers what the loop holds of the others, and the write of `p[1]` is reported `permission`. Home M8 (internal/notes/m8.md); the session that fixes it re-expects this test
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    p[1] = 2;  // <- here
    i++;
  }
  abort();
  return 0;
}
