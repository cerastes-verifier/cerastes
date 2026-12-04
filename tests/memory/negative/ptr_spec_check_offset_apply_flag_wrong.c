// expect: error uninitialized @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: 0065 item 10 (audit round C-c, T2): the flag row of a reading application at an offset in a `check`: `lastof(a + 1, 3)` reads cell 3, which is uninitialized, and the row is reported as `uninitialized` at the check (cell 0 is initialized and outside the interval, so it is not what the row is about)
// Pre-registered from the auditor's probe b2_apply_check of round C-c, before any run in this file: one `uninitialized` error (n_u_w: both modes)
#include <cerastes.h>

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int uninit_last(void)
{
  int a[4];
  a[0] = 1;
  a[1] = 2;
  a[2] = 3;
  CERASTES_CHECK(lastof(a + 1, 3) == 4 || a[0] == 1);  // <- here
  return a[1];
}
