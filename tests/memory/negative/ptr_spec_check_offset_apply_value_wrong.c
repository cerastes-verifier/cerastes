// expect: error check @ L25
// expect: error check @ L32
// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: 0065 item 10 (audit round C-c, T2): a reading application at an offset in a `check` whose VALUE is wrong, one function each: `first(a + 1, 3) == 1` (the read class's interval moved with the offset: cell 1 is 2, not 1), `lastof(&a[1], 2) == 4` (the last cell of `&a[1]` with count 2 is cell 2, which is 3) and `first(p + 2, 1) == 5` over a parameter (cell 2 is 6, not cell 1's 5)
// Pre-registered from the auditor's probe b2_apply_check of round C-c, before any run in this file: one `check` error each (n_v1, n_v2 and p_val: both modes)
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

int first_value(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(first(a + 1, 3) == 1);  // <- here
  return a[0];
}

int last_value(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(lastof(&a[1], 2) == 4);  // <- here
  return a[0];
}

int parameter_value(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(first(p + 2, 1) == 5);  // <- here
  return 0;
}
