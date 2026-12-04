// expect: error out-of-bounds @ L21
// expect: error permission @ L21
// expect: error permission @ L34
// expect: error invariant-entry @ L47
// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/ptr_spec_loop_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): the FRAMING rows of a quantifier at an offset in a loop invariant: over a local array `a + 2` with count 3 reads one past the array (out-of-bounds, and a permission row for the cell the loop does not hold); over a range held at `p + 1` the invariant reads one below it at `p` (permission) and one past its first cell at `p + 2` (permission, and invariant-entry because the entry fact does not cover the cell)
// Pre-registered from the auditor's probes of round C-c, before any run in this file: the rows of probes a9_l_past (out-of-bounds and permission at the invariant), a9_p_frame_below (permission) and a9_p_frame_past (invariant-entry and permission)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int past_array(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, a + 2, 3))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int below_range(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 3 <= n && n <= 100 && p[1] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}

int past_range(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 3 <= n && n <= 100 && p[1] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p + 2, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}
