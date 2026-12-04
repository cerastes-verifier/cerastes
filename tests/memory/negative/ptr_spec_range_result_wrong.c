// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_order.c
// Pins: 0065 item 7: the body returns p + n, one past the range: r < p + n fails at the return (the ordering is a statement: p + n is not before p + n)
// Pre-registered from record 0065 item 7 (Part C), before any run: postcondition at the return. RESTORED by test-mutator-2 (Task 3 item 3, on top of the cap, invariant 2): the range-result rule of `last` (an ordering in an ensures, `p <= r && r < p + n`, is a statement the body must meet) had no twin of its own after the merge into ptr_spec_result_order.c (its two twins there test the difference rule only)
#include <cerastes.h>

int *last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n)
{
  (void)n;
  return p + n;  // <- here
}
