// expect: error postcondition @ L24
// mode: c23
// twin: tests/memory/ptr_spec_range_offset_enumerator_bare_c.c
// c-only: C23 folds the bare enumerator of `p + N` to the offset 1; C++20 keeps it as an enumerator, which the encoder rejects as an array index (negative/ptr_spec_reject_enumerator_offset_bare.cpp)
// Pins: 0065 item 8 (owed pin): the twin of ptr_spec_range_offset_enumerator_bare_c.c, so that the C23 acceptance of `p + N` is an offset that is ANALYSED and not a vacuous one: the caller states that cell 0 is 8 after the call, the call touches cells 1 and up only, so cell 0 stays 7 and the postcondition fails
// Pre-registered before any run: one `postcondition` at the `return` line in c23
#include <cerastes.h>

enum { N = 1 };

void zero_from_one(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + N, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + N, n))
{
  (void)n;
  p[1] = 0;
}

int use_zero_from_one(void)
    CERASTES_ENSURES(r, r == 8)
{
  int a[4] = {7, 1, 2, 3};
  zero_from_one(a, 2);
  return a[0];  // <- here
}
