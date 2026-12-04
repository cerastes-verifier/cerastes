// expect: error invariant-entry @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_order_do_once.c
// Pins: record 0067 item 10: closes the S55 survivor group "bound-widened of the strict ordering row" of an `invariant(p < q)` (ptr_spec_order_do_once_wrong.c's row 79): p and q point into ONE array and are equal, so the object and null parts of the ordering hold and ONLY the strict comparison of the offsets fails, by exactly one
// Pre-registered from record 0067 item 10, before any run: one `invariant-entry` at the invariant in both modes
#include <cerastes.h>

int once_equal(void)
{
  int a[2] = {0, 0};
  int *p = a;
  int *q = a;
  int y = 0;
  CERASTES_INVARIANT(p < q)  // <- here
  do {
    y += 1;
  } while (0);
  return y + *p + *q;
}
