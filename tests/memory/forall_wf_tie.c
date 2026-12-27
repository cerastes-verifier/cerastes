// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0061 item 7 (b), 0082 item 11: a well-formedness tie is the read of its own root at its own slot; `tie_first` needs the first quantified slot, `tie_last` the last, `tie_formal` its own pointer's ghost (a tie one slot off, or to the other pointer's ghost, reports an `overflow` here)
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

CERASTES_PURE bool gt0(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int tie_first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n && n <= 100 && cerastes_forall(lt100, a, n) && a[0] + 1 > -2147483647)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
  return 0;
}

int tie_last(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n && n <= 100 && cerastes_forall(lt100, a, n) && a[n - 1] + 1 > -2147483647)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
  return 0;
}

int tie_formal(const int *a, const int *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 2 <= n && n <= 100 && cerastes_forall(lt100, a, n) && cerastes_forall(gt0, b, n) && a[0] + 1 > -2147483647)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
{
  (void)a;
  (void)b;
  (void)n;
  return 0;
}
