// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor group "assert-dropped of the check's own value row" of a `check` `f(a + 1, 3) == 5 || a[0] == 7` (ptr_spec_check_offset_apply_bounds_wrong.c's row 117): both arms read valid, owned, written elements and both are false, so the bounds, permission and flag rows hold and ONLY the check's own value row fails (check)
// Pre-registered from record 0067 item 10, before any run: one `check` error at the check in both modes
#include <cerastes.h>

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int both_arms_false(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(lastof(a + 1, 3) == 5 || a[0] == 7);  // <- here
  return a[0];
}
