// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor groups "amount-raised of the wildcard rows" of a reading application at an offset in a `check` (ptr_spec_argument_constant_first_wrong.c's rows 210 and 211, ptr_spec_check_offset_apply_*_wrong.c): the function holds only a read fraction of its range, which the wildcard rows of `first(p + 1, 3)` accept, and does not know the value, so only the value of the `check` fails; a row that asked for write permission would add a precondition error
// Pre-registered from record 0067 item 10, before any run: one `check` error in both modes
#include <cerastes.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

int shared_apply(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4))
{
  CERASTES_CHECK(first(p + 1, 3) == 9);  // <- here
  return p[0];
}
