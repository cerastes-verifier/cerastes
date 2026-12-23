// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/heldgroup_alias_reads_kept_loop_abort.c
// Pins: vacuity: a CERASTES_CHECK(false) after the loop, before `abort()`, fails, so that point is reachable
// Pre-registered from record 0075 item 9 (Amended in S16, Commit R-D: conditions (T) and (H)), before any run of the second build: check at the marked line, that error alone. Corrected after the first run with its positive (the c++20 warning on `v`): the line moved (question 160)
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
    CERASTES_CHECK(false);  // <- here
    abort();
  }
  return 0;
}

int main(void)
{
  return 0;
}
