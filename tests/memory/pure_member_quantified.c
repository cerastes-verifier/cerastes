// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 10 (F2): a pure function whose requires holds a quantified clause, applied at an array member p->val: in a contract (the clause is established in f__wf from the caller's own quantified clause, in the requires' state and, kept by reads(*t), in the ensures') and in a check (the clause's row, then the application); and a callee whose clause reads a[0] and a[n - 1], elements that the binder does not index (`smallest`)
// Pre-registered from record 0082 item 10 (F2) and T-S (m_appq_*), before the code: verifies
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

CERASTES_PURE bool between(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || (a[0] <= a[i] && a[i] <= a[n - 1]);
}

CERASTES_PURE int lowest(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(between, a, n))
{
  return a[0];
}

CERASTES_PURE int firstnn(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

int head(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val, 4))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == firstnn(t->val, 4) && r >= 0)
{
  return t->val[0];
}

int smallest(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(between, t->val, 4))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == lowest(t->val, 4))
{
  return t->val[0];
}

void checked(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  t->val[0] = 1;
  t->val[1] = 2;
  t->val[2] = 3;
  t->val[3] = 4;
  CERASTES_CHECK(firstnn(t->val, 4) >= 0);
}
