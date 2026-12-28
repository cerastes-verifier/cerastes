// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0082 item 6 (F2), M8: a correct contract over p->val under reads_range(p, n): a range over structures frames no quantified member array, so the quantifier is unframed (permission); a false alarm that stays
// Pre-registered from record 0082 item 6 (F2), before the code
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

void by_range(const struct table *p, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(p, n) && cerastes_forall(pos_at, p->val, 4)) // <- range
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
}
