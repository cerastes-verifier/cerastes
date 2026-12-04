// expect: error postcondition @ L24
// mode: c23
// twin: tests/memory/ptr_spec_range_offset_enumerator_c.c
// c-only: C23 folds the enumerator of `p + (N - 1)` to the offset 2; C++20 keeps it as an enumerator in an operator, which the checker rejects (negative/ptr_spec_reject_enumerator_offset.cpp)
// Pins: 0065 items 1 and 8 (il-analyst report 17 section 3): the twin of ptr_spec_range_offset_enumerator_c.c, so that the C23 acceptance of `p + (N - 1)` is an offset that is ANALYSED and not a vacuous one: the caller states that cell 0 is 8 after the call, and the call touches cells 2 and up only, so cell 0 stays 7 and the postcondition fails
// Pre-registered from il-analyst report 17 section 3 before any run: one `postcondition` at the `return` line in c23
#include <cerastes.h>

enum { N = 3 };

void fill_two(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + (N - 1), n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + (N - 1), n))
{
  (void)n;
  p[2] = 0;
}

int use_fill_two(void)
    CERASTES_ENSURES(r, r == 8)
{
  int a[4] = {7, 1, 2, 3};
  fill_two(a, 2);
  return a[0];  // <- here
}
