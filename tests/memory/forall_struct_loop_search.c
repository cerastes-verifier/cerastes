// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1b): a search by one member (the invariant says no element below i has the key) and the index of the maximum by a member (an invariant whose read the quantified variable does not index, p[j].val, in a loop invariant and the ensures)
// Pre-registered from record 0082 items 2 and 4 (F1b), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct E {
  int key;
  int val;
};

CERASTES_PURE bool key_not(int k, const struct E *p, int m, int t)
{
  return !(0 <= k && k < m) || p[k].key != t;
}

CERASTES_PURE bool val_le(int k, const struct E *p, int m, int j)
{
  return !(0 <= k && k < m) || p[k].val <= p[j].val;
}

int find(const struct E *p, int n, int t)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && -1 <= r && r < n && (r >= 0 || cerastes_forall(key_not, p, n, t)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(key_not, p, i, t))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].key == t) {
      return i;
    }
    i = i + 1;
  }
  return -1;
}

int max_index(const struct E *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n && cerastes_forall(val_le, p, n, r))
{
  int j = 0;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && 0 <= j && j < i && cerastes_forall(val_le, p, i, j))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].val > p[j].val) {
      j = i;
    }
    i = i + 1;
  }
  return j;
}
