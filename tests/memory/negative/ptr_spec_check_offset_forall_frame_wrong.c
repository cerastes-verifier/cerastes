// expect: error permission @ L20
// expect: error permission @ L28
// expect: error lifetime @ L34
// expect: error null-dereference @ L34
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): the FRAMING rows of a quantifier at an offset in a `check` over a parameter whose range is held at `p + 1` for two cells: the interval starts one below the range (`p`, count 2: permission) or one past its first cell (`p + 2`, count 2: permission), and a parameter with no range at all (`p + 1`, count 0: the argument's own rows, a lifetime error and a null-dereference error at the check)
// Pre-registered from the auditor's probe a6_check_pos of round C-c, before any run in this file: p_below and p_past one `permission` each, p_null one `lifetime` and one `null-dereference` at its line (both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int below_range(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(cerastes_forall(nonneg, p, 2));  // <- here
  return 0;
}

int past_range(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(cerastes_forall(nonneg, p + 2, 2));  // <- here
  return 0;
}

int no_range(int *p)
{
  CERASTES_CHECK(cerastes_forall(nonneg, p + 1, 0));  // <- here
  return 0;
}
