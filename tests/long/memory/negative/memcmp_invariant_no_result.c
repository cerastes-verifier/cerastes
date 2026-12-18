// expect: error postcondition @ L43
// mode: c23, c++20
// twin: tests/memory/verifast/memcmp.c
// Pins: memcmp.c, a dropped invariant conjunct: without `result == 0` the break at `i == count` leaves `result` unknown, so equal ranges are not shown to give 0; the one error is `postcondition` at the `return`; Pre-registered from the port's own claims (record 0075 Part P), before any run: postcondition at the marked line (UNSURE: that no loop row fails: `result` is assigned only before a break); moved to tests/long after the timed run (c23: Silicon timeout at 300 s on frozen/c2 under load; c++20 passed), the header line `timeout:` standing in the place of the separate `Pre-registered` line so that the expect line keeps its number
// timeout: 900
#include <cerastes.h>

CERASTES_PURE bool vf_same(int k, const char *a, const char *b, int i, int n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool vf_equal(const char *a, const char *b, int i, int n)
    CERASTES_REQUIRES(0 <= i && i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(vf_same, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(vf_same, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || (a[i] == b[i] && vf_equal(a, b, i + 1, n));
}

int vf_memcmp(const char *p1, const char *p2, int count)
    CERASTES_REQUIRES(0 <= count && cerastes_reads_range(p1, count) && cerastes_reads_range(p2, count))
    CERASTES_ENSURES(r, cerastes_reads_range(p1, count) && cerastes_reads_range(p2, count) && (r == 0) == vf_equal(p1, p2, 0, count))
{
  int result = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, p1, p2, 0, i))
  CERASTES_DECREASES(count - i)
  for (;; i++) {
    if (i == count) {
      break;
    }
    if (p1[i] < p2[i]) {
      result = -1;
      break;
    }
    if (p1[i] > p2[i]) {
      result = 1;
      break;
    }
  }
  return result;  // <- here
}
