// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_null.c
// Pins: a guard that is false on entry, over an object that the function holds by `reads`: the back edge asks the amount the entry took (nothing), which is below the half
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
// The back edge is reported at the loop body's closing brace (the line was set after the first run)
// The structure has one `const` member only, so that one row decides (changed after the first run)
#include <cerastes.h>
#include <stddef.h>

struct one {
  const int x;
};

int f(struct one *p, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && 1 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  struct one *c = p;
  int i = 0;
  CERASTES_INVARIANT((i == 0 || cerastes_owns(*c)) && c == p && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }  // <- here
  return c->x;
}
