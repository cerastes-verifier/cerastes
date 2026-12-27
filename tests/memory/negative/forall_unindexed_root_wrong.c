// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/forall_unindexed_read.c
// Pins: 0061 item 7, 0082 item 11: a read the binder does not index has its own root; `a[r]` read through `b` proves `a[i] <= a[r]` from the value `b[0]` holds
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

CERASTES_PURE bool le_at(int i, const int *a, int n, int r)
{
  return !(0 <= i && i < n) || a[i] <= a[r];
}

int from_contract(const int *a, const int *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 1) && 2 <= n && n <= 100 && b[0] == 100 && cerastes_forall(lt100, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, 1) && r == 0 && cerastes_forall(le_at, a, n, r))
{
  (void)a;
  (void)b;
  (void)n;
  return 0;  // <- here
}
