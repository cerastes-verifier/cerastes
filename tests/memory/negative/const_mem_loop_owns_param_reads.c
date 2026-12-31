// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_param.c
// Pins: the entry without the half: the function holds `reads(*p)` only
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
// The structure has one `const` member only, so that one row decides (changed after the first run)
#include <cerastes.h>
#include <stddef.h>

struct one {
  const int x;
};

void f(struct one *p, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}
