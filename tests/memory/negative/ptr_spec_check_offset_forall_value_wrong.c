// expect: error check @ L26
// expect: error check @ L33
// expect: error check @ L41
// expect: error check @ L48
// expect: error check @ L55
// expect: error check @ L62
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): a quantifier at an offset in a `check` whose VALUE is wrong, one function per element position: the last cell of the interval is negative, the first cell of the interval is negative, a parameter's cell at the offset is negative (`p[2] == -6`), and the three two-array forms (the second pair of cells out of order, the first pair out of order, and the reversed arguments with the last pair out of order); each fails at its check
// Pre-registered from the auditor's probe a6_check_pos of round C-c, before any run in this file: one `check` error each (v_last, v_first, p_val, t_w1, t_w2, t_revw: both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool le2(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

int last_cell(void)
{
  int a[4] = {1, 2, 3, -4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));  // <- here
  return a[0];
}

int first_cell(void)
{
  int a[4] = {1, -2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));  // <- here
  return a[0];
}

int parameter_cell(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == -6)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(cerastes_forall(nonneg, p + 1, 2));  // <- here
  return 0;
}

int pair_second(void)
{
  int a[4] = {0, 1, 3, 2};
  CERASTES_CHECK(cerastes_forall(le2, a + 1, a + 2, 2));  // <- here
  return a[0];
}

int pair_first(void)
{
  int a[4] = {0, 2, 1, 3};
  CERASTES_CHECK(cerastes_forall(le2, a + 1, a + 2, 2));  // <- here
  return a[0];
}

int pair_reversed(void)
{
  int a[4] = {5, 6, 3, 7};
  CERASTES_CHECK(cerastes_forall(le2, a + 2, a, 2));  // <- here
  return a[0];
}
