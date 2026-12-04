// expect: error out-of-bounds @ L25
// expect: error out-of-bounds @ L32
// expect: error out-of-bounds @ L39
// expect: error check @ L46
// expect: error out-of-bounds @ L46
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): the argument's own BOUND rows of a quantifier at an offset in a `check` over `int a[4]`: `a + 2` with count 3 reads cell 4 (out-of-bounds in the binder's read), `a + 5` forms an address beyond one past the end (out-of-bounds at the argument, even with count 0), `a + 4` with count 1 reads cell 4 (out-of-bounds), and `le2(a + 2, a, 3)` reads `a[2]`..`a[4]` against the first array (two errors at the line: the value does not hold and the third pair reads cell 4)
// Pre-registered from the auditor's probe a6_check_pos of round C-c, before any run in this file: b_past, b_arg and b_end1 one `out-of-bounds` each, t_past one `check` and one `out-of-bounds` at its line (both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool le2(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

int past_the_end(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 2, 3));  // <- here
  return a[0];
}

int argument_beyond_end(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 5, 0));  // <- here
  return a[0];
}

int one_cell_at_end(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 4, 1));  // <- here
  return a[0];
}

int two_arrays_past(void)
{
  int a[4] = {5, 6, 3, 7};
  CERASTES_CHECK(cerastes_forall(le2, a + 2, a, 3));  // <- here
  return a[0];
}
