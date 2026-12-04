// expect: error permission @ L27
// expect: error uninitialized @ L42
// expect: error permission @ L55
// expect: error permission @ L68
// mode: c23, c++20
// twin: tests/memory/ptr_spec_loop_offset_apply.c
// Pins: 0065 item 10 (audit round C-c, T2): the FRAMING and FLAG rows of a reading application at an offset in a loop invariant: the shifted interval ends one past the array (`lastof(a + 1, 4)` over four cells: permission, the loop does not hold the cell), cell 3 is uninitialized (`lastof(a + 1, 3)`: uninitialized), the interval starts one below a held range (`first(p, n)` with the range at `p + 1`: permission) and one past its first cell (`first(p + 2, n)`: permission); each disjunction `|| i >= 0` keeps the invariant itself true
// Pre-registered from the auditor's probes of round C-c, before any run in this file: the rows of probes b3s_n_past, b3s_n_uninit, b3s_p_below and b3s_p_past (one error each, both modes)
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

int past_array(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (lastof(a + 1, 4) == 4 || i >= 0))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int uninit_cell(void)
{
  int a[4];
  int i = 0;
  a[0] = 1;
  a[1] = 2;
  a[2] = 3;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (lastof(a + 1, 3) == 4 || i >= 0))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int below_range(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && p[1] == 3)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (first(p, n) == 3 || i >= 0))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}

int past_range(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && p[1] == 3)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (first(p + 2, n) == 3 || i >= 0))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}
