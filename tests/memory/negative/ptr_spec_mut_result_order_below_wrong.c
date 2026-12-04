// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_order.c
// Pins: record 0067 item 10: closes the S55 survivor group "conjunct-dropped, first conjunct of the `p <= r && r < p + n` row" (ptr_spec_range_result_wrong.c's row 73): the function returns `q`, the element BEFORE `p == q + 1` (a range atom below the pointer is not accepted, so `p` is the shifted pointer), so the second conjunct `r < p + n` holds and ONLY the first, `p <= r`, fails, by exactly one
// Pre-registered from record 0067 item 10, before any run: one `postcondition` at the return in both modes.
#include <cerastes.h>

int *before(int *q, int *p, int n)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_owns_range(q, n + 2) && p == q + 1)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n + 2) && p <= r && r < p + n)
{
  (void)n;
  (void)p;
  return q;  // <- here
}
