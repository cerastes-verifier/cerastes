// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/call_lend_local_range_cell.c
// Pins: record 0086 item 3: the callee keeps the parameter's cell it was lent after a local's range: what comes back is what its postcondition gives
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

void range_then_cell(int *a, int n, int *p)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n));

void owned(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int a[2] = {0, 0};
  range_then_cell(a, 2, p);
  a[0] = 1;
}
