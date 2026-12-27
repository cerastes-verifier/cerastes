// expect: error lifetime @ L17
// mode: c23, c++20
// twin: tests/memory/const_obj_local_array_16.c
// Pins: a callee keeps a share of the LAST element of a frozen array of 16: the exit at the const share fails. A freeze that stops one element short would leave that element whole, and nothing would fail
// Pre-registered from record 0078 item 2 (Part L) and counsel report 1 (change 3), before any run of this file
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(void)
{
  const int a[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  keep(&a[15]);
  return 0;  // <- here
}
