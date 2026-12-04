// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_forall.c
// Pins: record 0067 item 10: closes the S55 survivor groups "amount-raised of the wildcard rows" of a `forall` over a pointer parameter at an offset in a `check` (ptr_spec_check_offset_forall_flag_wrong.c's rows 65 and 66): the function holds only a read fraction of its range, which the wildcard rows accept, and does not know the values, so only the value row of the `check` fails; a row that asked for write permission would fail too, with a permission error
// Pre-registered from record 0067 item 10, before any run: one `check` error in both modes
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int shared_check(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4))
{
  CERASTES_CHECK(cerastes_forall(nonneg, p + 1, 3));  // <- here
  return p[0];
}
