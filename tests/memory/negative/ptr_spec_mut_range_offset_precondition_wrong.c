// expect: error precondition @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: record 0067 item 10: closes the S55 survivor groups "guard-true and bound-widened of the flag row" of an offset range at a call site (doc range_offset_error.c's row 132): the caller owns all of `a`, has written a[1] to a[3] and leaves a[0] unwritten, and lends two elements to a callee that wants three: the range rows (bounds, permissions, flags) all hold and ONLY the callee's `3 <= n` fails (precondition at the call); a flag row whose guard were `true` or widened to include element 0 would add an `uninitialized` error
// Pre-registered from record 0067 item 10, before any run: one `precondition` at the call in both modes
#include <cerastes.h>

void take(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 3 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)p;
  (void)n;
}

void lend_too_few(void)
{
  CERASTES_UNINIT int a[4];
  a[1] = 1;
  a[2] = 2;
  a[3] = 3;
  take(a, 2);  // <- here
}
