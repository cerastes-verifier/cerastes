// expect: error lifetime @ L18
// mode: c23, c++20
// twin: tests/memory/const_obj_local_jumps.c
// Pins: a callee keeps a share of a frozen scalar of a `do ... while (0)` just before a `continue`
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

void once(int n)
{
  do {
    const int k = n;
    if (n == 2) {
      keep(&k);
      continue;  // <- here
    }
  } while (0);
}
