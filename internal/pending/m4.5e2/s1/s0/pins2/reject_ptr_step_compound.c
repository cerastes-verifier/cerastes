// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c23, c++20
// twin: tests/memory/array_sum_two.c
// Pins: 0039 item 5, 0065 item 6 (Part B staging pin, retired by Part B): += and -= on a pointer are rejected today ("the operation eok_padd_assign", "eok_psubtract_assign"): a local, a local with -=, a parameter's copy, one function each
// Pre-registered from record 0065 item 6 (staged at Step 0 from R2's probe: the three rows are today's)
#include <cerastes.h>
#include <stddef.h>

int local_add(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  q += 1;  // <- here
  return 0;
}

int local_sub(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  q -= 1;  // <- here
  return 0;
}

int param_add(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  p += 1;  // <- here
  return 0;
}
