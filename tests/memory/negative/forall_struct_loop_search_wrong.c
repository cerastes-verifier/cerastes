// expect: error invariant-preserved @ L30
// expect: error invariant-preserved @ L47
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_search.c
// Pins: 0082 item 2 (F1b): `find` returns at the first element that is NOT the key, so the invariant that no element below i has it is not preserved; `max_index` takes the smaller value, so the invariant that val[j] is the largest so far is not preserved (both one error at the invariant)
// Pre-registered from record 0061 item 9 and record 0082 item 4 (F1b), before the code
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
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && -1 <= r && r < n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(key_not, p, i, t))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].key != t) {
      return i;
    }
    i = i + 1;
  }
  return -1;
}

int max_index(const struct E *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n)
{
  int j = 0;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && 0 <= j && j < i && cerastes_forall(val_le, p, i, j))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].val < p[j].val) {
      j = i;
    }
    i = i + 1;
  }
  return j;
}
