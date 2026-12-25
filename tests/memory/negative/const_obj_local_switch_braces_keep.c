// expect: error lifetime @ L19
// mode: c23, c++20
// twin: tests/memory/const_obj_local_switch.c
// Pins: a callee keeps a share of a frozen scalar in a braced `case` section: the exit at the `break` states the const share
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(int n)
{
  switch (n) {
  case 0: {
    const int k = 7;
    keep(&k);
    break;  // <- here
  }
  default:
    break;
  }
  return 0;
}
