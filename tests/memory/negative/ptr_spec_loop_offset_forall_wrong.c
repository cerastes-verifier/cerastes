// expect: error invariant-entry @ L19
// expect: error invariant-preserved @ L31
// expect: error invariant-preserved @ L44
// mode: c23, c++20
// twin: tests/memory/ptr_spec_loop_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): a quantifier at an offset in a loop invariant over a local array, three ways to break it: the array's last quantified element is negative on entry (invariant-entry), the body writes a negative inside the interval at `a[1]` (invariant-preserved), the body writes a negative at the interval's last cell `a[3]` through the `&a[1]` spelling (invariant-preserved)
// Pre-registered from the auditor's probes of round C-c, before any run in this file: the rows of probes a9_l_entry, a9_l_w1 and a9_l_w3 (one error each, both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int entry(void)
{
  int a[4] = {1, 2, 3, -4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, a + 1, 3))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int preserved_inside(void)
{
  int a[4] = {-1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, a + 1, 3))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[1] = -5;
    i++;
  }
  return a[0];
}

int preserved_last(void)
{
  int a[4] = {-1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, &a[1], 3))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[3] = -5;
    i++;
  }
  return a[0];
}
