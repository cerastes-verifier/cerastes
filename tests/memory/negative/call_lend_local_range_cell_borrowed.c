// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/call_lend_local_range_cell.c
// Pins: record 0086 item 3: a cell held for reading only is lent after a local's range to a callee that writes it
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

void range_then_cell(int *a, int n, int *p)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p));

void owned(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int a[2] = {0, 0};
  range_then_cell(a, 2, p);
  a[0] = 1;
}
