// expect: error lifetime @ L25
// mode: c23, c++20
// twin: tests/memory/const_obj_local_switch_leave.c
// Pins: a callee keeps a share of a frozen scalar declared directly in a `switch` body, just before a `continue` out of it
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    switch (i) {
    default:;
      const int k = 4;
      i++;
      if (i == 2) {
        keep(&k);
        continue;  // <- here
      }
      break;
    }
  }
  return i;
}
