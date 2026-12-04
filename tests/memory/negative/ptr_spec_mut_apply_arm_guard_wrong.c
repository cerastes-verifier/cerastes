// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor groups "guard-true of the second arm's bound, permission and flag rows" of a `check` `f(a + 1, 3) == 4 || a[4] == 1` (ptr_spec_check_offset_apply_bounds_wrong.c's rows 114 to 116): the first arm is true, so the guard of the second arm's rows is false and the read `a[4]` past the end is never formed; the one error is the failing second `check` on the SAME line (the mutation check mutates the rows of the expected line only), so a mutant whose guard is `true` draws a new `out-of-bounds`, `permission` or `uninitialized` error at that line
// Pre-registered from record 0067 item 10, before any run: one `check` error in both modes, at the line with both checks (the first verifies)
#include <cerastes.h>

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int guarded_arm(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(lastof(a + 1, 3) == 4 || a[4] == 1); CERASTES_CHECK(a[0] == 2);  // <- here
  return a[0];
}
