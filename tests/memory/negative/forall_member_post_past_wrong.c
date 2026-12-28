// expect: error permission @ L24
// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0082 item 11 (F2), the carrier of the framing row of a member array in the state after a call, over a global structure and over a parameter (no other test fails on it): a declaration without a body ensures a clause over one element more than the member has, which the row alone reports; a caller takes the clause on
// Pre-registered from record 0082 items 4 and 6 (F2), before the run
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

struct table gt;

void past_global(void)
    CERASTES_REQUIRES(cerastes_reads(gt))
    CERASTES_ENSURES(cerastes_reads(gt) && cerastes_forall(pos_at, gt.val, 5)); // <- ensg

void takes_global(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(cerastes_owns(gt))
{
  past_global();
}

void past_formal(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(cerastes_reads(*t) && cerastes_forall(pos_at, t->val, 5)); // <- ensf

void takes_formal(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  past_formal(t);
}
