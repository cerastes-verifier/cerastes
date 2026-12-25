// expect: error lifetime @ L22
// mode: c23, c++20
// twin: tests/memory/const_obj_local_jumps.c
// Pins: a callee keeps a share of the OUTER of two frozen locals that a `goto` out of an inner `switch` leaves
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int f(int n)
{
  int r = 0;
  {
    const int k = 1;
    switch (n) {
    case 1: {
      const int j = 2;
      keep(&k);
      r = j;
      goto out;  // <- here
    }
    default:
      break;
    }
  }
out:
  return r;
}
