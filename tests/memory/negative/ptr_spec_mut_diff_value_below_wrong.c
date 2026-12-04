// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_order.c
// Pins: record 0067 item 10: closes the S55 survivor group "bound-widened of the `p <= r` ordering row" of `p <= r && r - p == k` (ptr_spec_diff_value_wrong.c's row 74): the function returns `q`, the element BEFORE `p == q + 1` (a range atom below the pointer is not accepted, so `p` is the shifted pointer), and `k == -1`: the difference conjunct holds and ONLY the ordering `p <= r` fails, by exactly one
// Pre-registered from record 0067 item 10, before any run: one `postcondition` at the return in both modes
#include <cerastes.h>

int *step_back(int *q, int *p, int n, int k)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_owns_range(q, n + 2) && p == q + 1 && k == -1)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n + 2) && p <= r && r - p == k)
{
  (void)n;
  (void)p;
  (void)k;
  return q;  // <- here
}
