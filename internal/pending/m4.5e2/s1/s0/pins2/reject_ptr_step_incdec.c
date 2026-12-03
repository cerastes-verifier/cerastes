// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L49
// mode: c23, c++20
// twin: tests/memory/array_sum_two.c
// Pins: 0039 item 3, 0065 item 6 (Part B staging pin, retired by Part B): ++ and -- on a pointer are rejected today with a text that names no session: a local after and before, a local decremented, a parameter's copy, a cell (an address-taken pointer through *pp), one function each
// Pre-registered from record 0065 item 6 (staged at Step 0 from R2's probe: the five rows are today's)
#include <cerastes.h>
#include <stddef.h>

int local_post(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  q++;  // <- here
  return 0;
}

int local_pre(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  ++q;  // <- here
  return 0;
}

int local_postdec(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  q--;  // <- here
  return 0;
}

int param_post(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  p++;  // <- here
  return 0;
}

int cell_post(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  int **pp = &q;
  (*pp)++;  // <- here
  return 0;
}
