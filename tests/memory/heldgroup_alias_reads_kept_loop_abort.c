// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671, condition (T), C2 (probe n8): a CORRECT program: in the branch that tested `p == q` the callee keeps the share, a loop reads the literal and `f` ends in `abort()`; the lend keeps the own amount
// Pre-registered from record 0075 item 9 (Amended in S16, Commit R-D: conditions (T) and (H)), before any run of the second build: verifies in both modes (as today). Corrected after the first run: the probe's `v = q[0]` drew a set-but-never-used warning in c++20, so the loop reads `(void)q[0]` (question 160)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

void other(void)
{
  (void)"xyz"[0];
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *q = "abc";
  if (p == q) {
    keepr(p);
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 1)
    CERASTES_DECREASES(1 - i)
    while (i < 1) {
      (void)q[0];
      i++;
    }
    abort();
  }
  return 0;
}

int main(void)
{
  return 0;
}
