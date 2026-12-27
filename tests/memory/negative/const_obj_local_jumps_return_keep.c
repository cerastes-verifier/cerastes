// expect: error lifetime @ L23
// mode: c23, c++20
// twin: tests/memory/const_obj_local_jumps.c
// Pins: a callee keeps a share of the outer of two frozen locals that a `return` out of an inner loop leaves
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  const int k = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    const int j = 2;
    if (i == 2) {
      keep(&k);
      return j;  // <- here
    }
    i++;
  }
  return 0;
}
