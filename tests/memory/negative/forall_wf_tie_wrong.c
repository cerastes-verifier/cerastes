// expect: error overflow @ L18
// mode: c23, c++20
// twin: tests/memory/forall_wf_tie.c
// Pins: 0061 item 7 (b), 0082 item 11: `a[0]` is tied to `a`'s ghost, which has no upper bound; a tie to `b`'s ghost at `b`'s slot would bound it and nothing would be reported
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

CERASTES_PURE bool gt0(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int tie_formal_wrong(const int *a, const int *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 2 <= n && n <= 100 && cerastes_forall(gt0, a, n) && cerastes_forall(lt100, b, n) && a[0] + 1 > -2147483647)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
{
  (void)a;
  (void)b;
  (void)n;
  return 0;
}
