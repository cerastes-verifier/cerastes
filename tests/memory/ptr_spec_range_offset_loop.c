// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8 ("the loop's range place (bounds at their entry values)", Part C's loop sub-step; record 0060 item 11's fill and search over a range at the constant or symbolic offset): a FILL loop over `owns_range(p + k, n)` that writes `p[k + i]` (the range place carries [offset_of(p) + k, + n) through the loop, the stores pass the bound and permission rows, the range comes back at the same offset) and its caller with a local array that lends [1, 4) and keeps `a[0]` (outside the lent range: framed through the call); a SEARCH loop over `reads_range(p + 1, n)` that returns inside the body, whose invariant reads `p[i - 1]` under `i == 1 ||` (inside the range, framed by the loop's range place) and whose ensures reads `p[r]` under `1 <= r <= n`, and its caller with a local array
// Pre-registered from record 0065 item 8 and record 0060 item 11, before any run: verifies. No quantifier: the quantifier's `p + k` argument is item 10's and not built for loops. UNSURE (all fail closed if wrong): (1) the first run of a loop whose range place has a SYMBOLIC offset `k` (S52 (a) verified a loop place at a constant offset); (2) `k <= 1000 && n <= 1000` are stated so that `k + i` and `n + 1` cannot overflow (no row about them is the point of the test); (3) the callers' local arrays `int a[4]` passed as `a` to a callee whose atom is at an offset (probed only with parameter callers), the `{7, 0, 0, 0}` initializer and `r == 7` through the call (the framing of an element outside the lent range), and the conversion of `int a[4]` to `const int *`; (4) the invariant element read `p[i - 1]` at offset 1 (an element read in an invariant at an offset range's place)
#include <cerastes.h>

void fill_from(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 1000 && 0 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[k + i] = i;
    i++;
  }
}

int use_fill(void)
    CERASTES_ENSURES(r, r == 7)
{
  int a[4] = {7, 0, 0, 0};
  fill_from(a, 1, 3);
  return a[0];
}

int search_from_one(const int *p, int n, int x)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 0 <= n && n <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && (r == -1 || (1 <= r && r <= n && p[r] == x)))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n + 1 && (i == 1 || p[i - 1] != x)) CERASTES_DECREASES(n + 1 - i) while (i <= n) {
    if (p[i] == x) {
      return i;
    }
    i++;
  }
  return -1;
}

int use_search(void)
    CERASTES_ENSURES(r, r == -1 || (1 <= r && r <= 3))
{
  int a[4] = {5, 6, 7, 8};
  return search_from_one(a, 3, 8);
}
