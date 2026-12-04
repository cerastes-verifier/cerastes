// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_order_statement.c
// Pins: record 0067 item 10: closes the S55 survivor group "bound-widened of the `<=` ordering row" of a `check(q <= p)` (doc pointer_order_statement_error.c's row 78): q is one element AFTER p in ONE array, so the object and null parts of the ordering hold and ONLY the comparison of the offsets fails, by exactly one
// Pre-registered from record 0067 item 10, before any run: one `check` error in both modes
#include <cerastes.h>

int order_one_off(void)
{
  int a[2] = {0, 0};
  int *p = a;
  int *q = a + 1;
  CERASTES_CHECK(q <= p);  // <- here
  return *p + *q;
}
