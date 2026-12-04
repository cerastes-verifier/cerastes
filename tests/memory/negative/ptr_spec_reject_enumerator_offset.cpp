// expect: rejected cerastes-unsupported_expression @ L11
// mode: c++20
// twin: tests/memory/ptr_spec_range_offset_enumerator_c.c
// Pins: 0065 items 1 and 8 (audit round C-c, finding V1; il-analyst report 17 section 3: `N - 1` was ACC in C++20 before and is REJECTED now): in C++20 an atom's base offset that names an enumerator inside an operator, `p + (N - 1)` with `enum { N = 3 }`, is rejected at its C line (the checker does not compute an enumerator there; write the number or `2 - 1`); the same program verifies in C23, whose front end folds the enumerator (ptr_spec_range_offset_enumerator_c.c, the twin of this pin)
// Pre-registered from il-analyst report 17 section 3 before any run: rejected at the marked line in c++20; UNSURE: the tag (unsupported_expression, as ptr_spec_reject_negative_constants_enumerator.cpp)
#include <cerastes.h>

enum { N = 3 };

void fill_two(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + (N - 1), n) && 1 <= n && n <= 100)  // <- here
{
  (void)n;
  p[2] = 0;
}
