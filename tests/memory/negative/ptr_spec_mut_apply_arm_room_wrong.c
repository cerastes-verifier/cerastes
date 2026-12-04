// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor groups "assert-dropped of the second arm's permission row" of a `check` `f(p + 1, 3) == 5 || p[0] == 1` (ptr_spec_check_offset_apply_bounds_wrong.c's row 115): the function holds `p + 1` onwards, so the bounds row of the read `p[0]` holds (the room is stated by the constant offset, as in ptr_spec_range_offset_read_below_wrong.c) and the permission row of the read fails (the driver reports that one error; the rows after it are not reached)
// Pre-registered from record 0067 item 10, before any run: one `permission` at the check in both modes. UNSURE: the flag and value rows may add an `uninitialized` and a `check` error at the same line (the preview with `cerastes verify` showed one error)
#include <cerastes.h>

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int below_in_second_arm(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && n == 3)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  CERASTES_CHECK(lastof(p + 1, 3) == 5 || p[0] == 1);  // <- here
  return n;
}
