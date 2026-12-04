// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (audit round C-c, T2): a quantifier at an offset in a `check`, the positives of every row: `a + 1` and `&a[1]` over a local array whose cell 0 is negative (the interval starts at the offset), a shorter count that leaves a negative cell out, an array whose cell 0 is UNINITIALIZED (the flag row is the interval's), the empty quantifier one past the end (`a + 4` with count 0), a pointer parameter whose range is held at `p + 1`, and two array arguments at two offsets (`a + 1` against `a + 2`, and `a + 2` against `a`)
// Pre-registered from the auditor's probe a6_check_pos of round C-c, before any run in this file: verifies (its functions v_ok, v_ok2, v_short, f_ok, b_end, p_ok, t_ok and t_rev: verified in both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool le2(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

int at_offset(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));
  return a[0];
}

int at_address(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 3));
  return a[0];
}

int shorter_count(void)
{
  int a[4] = {1, 2, 3, -4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 2));
  return a[0];
}

int uninit_below(void)
{
  int a[4];
  a[1] = 1;
  a[2] = 2;
  a[3] = 3;
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));
  return a[1];
}

int empty_at_end(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, a + 4, 0));
  return a[0];
}

int on_parameter(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(cerastes_forall(nonneg, p + 1, 2));
  (void)p;
  return 0;
}

int two_arrays(void)
{
  int a[4] = {9, 1, 2, 3};
  CERASTES_CHECK(cerastes_forall(le2, a + 1, a + 2, 2));
  return a[0];
}

int two_arrays_reversed(void)
{
  int a[4] = {5, 6, 3, 4};
  CERASTES_CHECK(cerastes_forall(le2, a + 2, a, 2));
  return a[0];
}
