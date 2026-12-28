// expect: error check @ L25
// expect: error precondition @ L45
// expect: error function-type:precondition @ L63
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 item 11 (F2), the carrier of a `check`'s row, a call's row and a conversion's row that read a member array without its own test (the lint does not ask it): each clause is true of the dummy value 0 and false of the -1 that the array holds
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

struct table gt;

int in_check(void)
{
  struct table s = {4, {1, -1, 3, 4}};
  CERASTES_CHECK(cerastes_forall(nonneg, s.val, 4)); // <- chk
  return s.len;
}

int head(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val, 4))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r >= 0)
{
  return t->val[2];
}

int negative_call(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(r, cerastes_owns(*t))
{
  t->val[0] = 1;
  t->val[1] = -1;
  t->val[2] = 3;
  t->val[3] = 4;
  t->len = 4;
  return head(t); // <- pre
}

void needy(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(nonneg, gt.val, 4))
    CERASTES_ENSURES(cerastes_reads(gt))
{
}

typedef void reads_fn(void)
    CERASTES_REQUIRES(cerastes_reads(gt))
    CERASTES_ENSURES(cerastes_reads(gt));

void through_reads(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(cerastes_owns(gt))
{
  gt.val[1] = -1;
  reads_fn *f = needy; // <- needs
  f();
}
