// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_folded.c
// Pins: 0065 items 1 and 8 (audit round C-c, finding V1; il-analyst report 17 section 3, rows that CHANGED): an atom's base offset built of constants that the checker cannot compute is rejected at its C line, in both modes: a shift (`p + (1 << 1)`, a positive value that was accepted before), an unsigned difference (`p + (0u - 1)`, an error row `overflow` before) and a sum past `int` (`p + (2147483647 + 1)`, rows `check` and `overflow` before). The positive twin names the spelling that stays accepted, `p + (2 - 1)`
// Pre-registered from il-analyst report 17 section 3 before any run: rejected at each marked line; UNSURE: the tag (unsupported_expression, as the other V1 pins)
#include <cerastes.h>

int shift_left(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (1 << 1), n))  // <- here
{
  (void)p;
  return 0;
}

int unsigned_difference(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (0u - 1), n))  // <- here
{
  (void)p;
  return 0;
}

int past_int(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (2147483647 + 1), n))  // <- here
{
  (void)p;
  return 0;
}
