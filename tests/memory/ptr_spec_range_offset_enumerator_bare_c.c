// expect: verified
// expect: native-ok
// mode: c23
// c-only: C23 folds the bare enumerator of `p + N` to the offset 1; C++20 keeps it as an enumerator, which the encoder rejects as an array index (negative/ptr_spec_reject_enumerator_offset_bare.cpp)
// Pins: 0065 item 8 ("As built", the offset's type; owed pin): an atom's base offset written as a BARE enumerator, `owns_range(p + N, n)` with `enum { N = 1 }`, is the offset 1 in C23, whose front end folds the enumerator, and verifies; the call keeps cell 0 (below the range), which the caller's postcondition reads. In C++20 the same program is rejected (negative/ptr_spec_reject_enumerator_offset_bare.cpp). The twin is negative/ptr_spec_range_offset_enumerator_bare_c_wrong.c
// Pre-registered from record 0065 item 8's "As built" paragraph ("an enumerator is accepted in C23 and refused in C++20", pinned) before any run: verified in c23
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
    CERASTES_ENSURES(r, r == 7)
{
  int a[4] = {7, 1, 2, 3};
  zero_from_one(a, 2);
  return a[0];
}
