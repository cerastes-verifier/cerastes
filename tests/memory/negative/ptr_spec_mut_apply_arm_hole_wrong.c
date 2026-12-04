// expect: error uninitialized @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor group "assert-dropped of the second arm's flag row" of a `check` `f(a + 1, 3) == 5 || a[0] == 1` (ptr_spec_check_offset_apply_bounds_wrong.c's row 116): the first arm is false and reads the written cells 1 to 3; the second arm reads `a[0]`, which is in bounds and owned but never written, so only the flag row fails
// Pre-registered from record 0067 item 10, before any run: one `uninitialized` at the check in both modes
#include <cerastes.h>

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int unwritten_in_second_arm(void)
{
  CERASTES_UNINIT int a[4];
  a[1] = 2;
  a[2] = 3;
  a[3] = 4;
  CERASTES_CHECK(lastof(a + 1, 3) == 5 || a[0] == 1);  // <- here
  return a[1];
}
