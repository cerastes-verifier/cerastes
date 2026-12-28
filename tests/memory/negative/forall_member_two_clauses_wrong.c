// expect: error permission @ L28
// expect: error permission @ L35
// expect: error postcondition @ L38
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0082 item 11 (F2), the carriers of a framing row of a member array dropped where another row of the method names the same ghost (the lint asks one framing row for each ghost, not one for each clause or read): `two_counts` has a second clause over one element more than the member has, whose row alone reports it; `unheld_now` ensures a clause that reads each element before and after and holds the array in neither state of the postcondition, so that the row of the read after is its own
// Pre-registered from record 0082 items 4 and 6 (F2), before the run
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool grew(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || cerastes_old(a[i]) <= a[i];
}

void two_counts(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val, 4))
    CERASTES_REQUIRES(cerastes_forall(nonneg, t->val, 5)) // <- two
{
  (void)t;
}

void unheld_now(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_forall(grew, t->val, 4)) // <- ens
{
  (void)t;
} // <- end
