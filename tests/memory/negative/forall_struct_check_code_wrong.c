// expect: error check @ L25
// expect: error invariant-entry @ L33
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_code.c
// Pins: 0082 item 2 (F1b): without the quantified clause in the `requires`, the check over the members fails (check) and the invariant fails at entry (invariant-entry)
// Pre-registered from record 0061 items 9 and 10 and record 0082 item 2 (F1b), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

void in_check(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
{
  (void)p;
  (void)n;
  CERASTES_CHECK(cerastes_forall(x_pos, p, n));  // <- here
}

void in_loop(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_pos, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
