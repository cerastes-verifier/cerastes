// expect: verified
// expect: native-ok
// mode: c23
// c-only: C23 folds the enumerator of `p + (N - 1)` to the offset 2; C++20 keeps it as an enumerator in an operator, which the checker rejects (negative/ptr_spec_reject_enumerator_offset.cpp)
// Pins: 0065 items 1 and 8 (audit round C-c, finding V1; il-analyst report 17 section 3, outcomes PER MODE): an atom's base offset written with an enumerator inside an operator, `p + (N - 1)` with `enum { N = 3 }`, is the offset 2 in C23, whose front end folds the enumerator, and verifies; the same program is REJECTED in C++20 (negative/ptr_spec_reject_enumerator_offset.cpp: the checker cannot compute an enumerator in an operator there). C-only on purpose: the mode line is the pin. The twin is negative/ptr_spec_range_offset_enumerator_c_wrong.c
// Pre-registered from il-analyst report 17 section 3 (`N - 1`: C23 ACC:check, C++20 REJECTED) before any run: verified in c23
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
    CERASTES_ENSURES(r, r == 7)
{
  int a[4] = {7, 1, 2, 3};
  fill_two(a, 2);
  return a[0];
}
