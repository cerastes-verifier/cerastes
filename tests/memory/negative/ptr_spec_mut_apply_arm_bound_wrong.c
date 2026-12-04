// expect: error out-of-bounds @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor groups "assert-dropped and bound-widened of the second arm's bound row" of a `check` `f(a + 1, 3) == 5 || a[4] == 1` (ptr_spec_check_offset_apply_bounds_wrong.c's row 114): the first arm is false, so the second arm's read of `a[4]`, one past the end of `int a[4]`, is formed and its bounds row fails
// Pre-registered from record 0067 item 10, before any run: one `out-of-bounds` at the check in both modes. UNSURE: the permission row of the read may report a second error at the same line (then the first run adds it, once)
#include <cerastes.h>

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int beyond_in_second_arm(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(lastof(a + 1, 3) == 5 || a[4] == 1);  // <- here
  return a[0];
}
