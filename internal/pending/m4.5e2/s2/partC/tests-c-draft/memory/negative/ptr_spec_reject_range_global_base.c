// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 items 1, 7 and 9 (question 491): the base of a range or an element atom in a contract is a pointer parameter: a global array's `g + 1` and `g[1]` are rejected at their C line (M8)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r13, e16 (gate open))
#include <cerastes.h>

int g[8];

int f_range(int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(g + 1, n))  // <- here
{
  return n;
}

int f_elem(int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(g[1]))  // <- here
{
  return n;
}
