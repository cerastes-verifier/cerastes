// expect: error precondition @ L25
// expect: error precondition @ L32
// expect: error out-of-bounds @ L39
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: 0065 item 10 (audit round C-c, T2): the argument's own BOUND rows of a reading application at an offset in a `check` over `int a[4]`: `lastof(a + 1, 4)` and `first(a + 4, 1)` ask the callee's `reads_range` for cells beyond the array (precondition: the check's call to the callee needs a range that is within the object), and `first(a + 5, 1)` forms an address beyond one past the end (out-of-bounds at the argument); each disjunction keeps the check's own value true
// Pre-registered from the auditor's probe b2_apply_check of round C-c, before any run in this file: n_past and n_past2 one `precondition` each, n_arg one `out-of-bounds` (both modes)
#include <cerastes.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int range_past_end(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(lastof(a + 1, 4) == 4 || a[0] == 1);  // <- here
  return a[0];
}

int one_cell_at_end(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(first(a + 4, 1) == 4 || a[0] == 1);  // <- here
  return a[0];
}

int argument_beyond_end(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(first(a + 5, 1) == 4 || a[0] == 1);  // <- here
  return a[0];
}
