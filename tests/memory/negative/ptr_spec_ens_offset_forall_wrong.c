// expect: error postcondition @ L25
// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/ptr_spec_ens_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): a quantifier at an offset in an `ensures`, broken two ways: a body that writes INSIDE the quantified interval (`p[1] = INT_MAX` while the ensures says every cell of `p + 1` is below 100: postcondition at the `return`, the ensures clause is the note), and a caller that reads cell 0 of the array it passed to a callee whose ensures covers `p + 1` only (`a[0] > 0` does not follow: check)
// Pre-registered from the auditor's probe a7_wf of round C-c, before any run in this file: one `postcondition` (k_owns_post) and one `check` (use_fill_w), both modes
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

CERASTES_PURE bool gt0(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int write_inside(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_forall(lt100, p + 1, n - 1))
{
  (void)n;
  p[1] = 2147483647;
  return 0;  // <- here
}

void fill(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(gt0, p + 1, n - 1));

int read_cell_zero(void)
{
  int a[3] = {0, 0, 0};
  fill(a, 3);
  CERASTES_CHECK(a[0] > 0);  // <- here
  return a[0];
}
