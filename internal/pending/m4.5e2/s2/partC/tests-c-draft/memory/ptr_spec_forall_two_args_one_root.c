// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (S52 (e), the rule it adds): TWO pointer arguments over one root (`forall(nondec, p, p + 1, n - 1)`: the array is sorted): the tie between the two read classes' slots, `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)`, is what lets `f12` conclude `p[1] <= p[2]` (class 0's slot 1 is class 1's slot 0 shifted: the second class's index 1 is element 2); with the second offset dropped from the tie a false claim verifies (two spike mutants)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies. UNSURE: only that the gate-open build reaches the lowering (probe a05: the checker's old text refused it)
#include <cerastes.h>

CERASTES_PURE bool nondec(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

int f01(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[0] <= p[1] ? 1 : 0;
}

int f12(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[1] <= p[2] ? 1 : 0;
}

int use_sorted(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  return f12(a, 3);
}
