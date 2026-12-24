// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_reads_params.c
// Pins: the `ensures` says the result is `*p` (or 0), but the `return` inside the loop gives `*q`, which may be another cell
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *b, const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_reads(*p) && cerastes_reads(*q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_reads(*p) && cerastes_reads(*q) && (r == 0 || r == *p))
{
  (void)b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (*p == i) {
      return *q;  // <- here
    }
    i++;
  }
  return 0;
}
