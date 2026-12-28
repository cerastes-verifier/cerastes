// expect: error invariant-preserved @ L23
// mode: c23, c++20
// twin: tests/memory/forall_max_index.c
// Pins: 0061 item 9, 0082 item 11: the loop form of forall_unindexed_root_wrong.c (`a[m]` read through `b`)
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

CERASTES_PURE bool le_at(int i, const int *a, int n, int r)
{
  return !(0 <= i && i < n) || a[i] <= a[r];
}

void from_loop(const int *a, const int *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 1) && 2 <= n && n <= 100 && b[0] == 100 && cerastes_forall(lt100, a, n))
    CERASTES_ENSURES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 1))
{
  int i = 1;
  [[maybe_unused]] int m = 0;
  CERASTES_INVARIANT(1 <= i && i <= n && m == 0 && cerastes_forall(lt100, a, n) && cerastes_forall(le_at, a, i, m) && b[0] == 100)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
