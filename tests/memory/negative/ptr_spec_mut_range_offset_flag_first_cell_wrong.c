// expect: error uninitialized @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: record 0067 item 10: closes the S55 survivor groups "assert-dropped / bound-widened d_int flag row", "guard-true v_int permission row" and "guard-true d_int permission row" of an offset range at a call site (doc range_offset_error.c's rows 130 to 132): the caller owns [1, 4) of a local array and has written a[2] and a[3] but not a[1]: the bounds and the permission rows hold, ONLY the flag row of the call fails, for its first cell alone (uninitialized at the call)
// Pre-registered from record 0067 item 10, before any run: one `uninitialized` at the call, in both modes
#include <cerastes.h>

void take(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 3 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)p;
  (void)n;
}

void lend_with_a_hole(void)
{
  CERASTES_UNINIT int a[4];
  a[0] = 0;
  a[2] = 2;
  a[3] = 3;
  take(a, 3);  // <- here
}
