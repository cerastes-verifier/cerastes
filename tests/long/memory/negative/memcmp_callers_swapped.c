// expect: error check @ L53
// mode: c23, c++20
// timeout: 900
// twin: tests/long/memory/memcmp_callers.c
// Pins: memcmp_callers.c with its two checks swapped (`differ == 0`, `same != 0`): the contract's two directions are both used by the callers, so a swapped check fails; one error, `check` at the first swapped check (Audit P S1)
// Pre-registered (Audit P S1): `check` at each of the two swapped checks. First-run correction (question 160): only the first is reported, at the line marked (frozen/c2, c23 71 s, c++20 61 s): the failed check leaves `differ == 0` in the state, which contradicts the contents of the two arrays, so the second check holds there [I]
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
  CERASTES_CHECK(differ == 0);  // <- here
  int same = vf_memcmp(a, c, 2);
  CERASTES_CHECK(same != 0);
  (void)differ;
  (void)same;
}
