// expect: verified
// expect: native-ok
// mode: c23, c++20
// timeout: 900
// Pins: tests/memory/verifast/memcmp.c (Audit P S1), the contract of `vf_memcmp` read through callers: the body of memcmp.c with a caller pair added, `{1, 2}` against `{1, 3}` gives `r != 0` and `{1, 2}` against `{1, 2}` gives `r == 0` (both directions of `(r == 0) == vf_equal(..)`, which memcmp.c itself has no caller to use); the original VeriFast file has no caller. In tests/long (the audit's runs: 58 s each mode; this session's, 157 s and 215 s with four runs at once on a loaded machine); twin: tests/long/memory/negative/memcmp_callers_swapped.c
// Expectation (Audit P S1), before the run of this file: verifies in both modes; first runs on frozen/c2 (c23 157 s, c++20 215 s, load average above 20)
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
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, p1, p2, 0, i) && result == 0)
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
  return result;
}

void callers(void)
{
  char a[2] = {1, 2};
  char b[2] = {1, 3};
  char c[2] = {1, 2};
  int differ = vf_memcmp(a, b, 2);
  CERASTES_CHECK(differ != 0);
  int same = vf_memcmp(a, c, 2);
  CERASTES_CHECK(same == 0);
  (void)differ;
  (void)same;
}
