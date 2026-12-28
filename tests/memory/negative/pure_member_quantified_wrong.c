// expect: error precondition @ L43
// expect: error precondition @ L49
// expect: error precondition @ L56
// expect: error precondition @ L69
// expect: error precondition @ L73
// mode: c23, c++20
// twin: tests/memory/pure_member_quantified.c
// Pins: 0082 item 10 (F2) twin: contracts whose one fault is that the callee's quantified clause is not established at the member (the f__wf row of that clause: T-S's x_appqrow): `no_fact_ensures` and `no_fact_requires` have nothing about t->val, `owns_keeps_nothing` has the clause in its requires and applies the function after the call under owns(*t); `wrong_element` checks an application over a member that holds -1; `unsorted` applies `lowest`, whose clause reads a[0] and a[n - 1], to a member of which only non-negativity is known
// Pre-registered from record 0082 item 10 (F2) and T-S (x_appqrow), before the code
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

void no_fact_ensures(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(cerastes_reads(*t) && firstnn(t->val, 4) >= 0) // <- wfe
{
  (void)t;
}

void no_fact_requires(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && firstnn(t->val, 4) >= 0) // <- wfr
{
  (void)t;
}

void owns_keeps_nothing(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t) && cerastes_forall(nonneg, t->val, 4))
    CERASTES_ENSURES(cerastes_owns(*t) && firstnn(t->val, 4) >= 0) // <- kept
{
  (void)t;
}

void wrong_element(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  t->val[0] = 1;
  t->val[1] = -1;
  t->val[2] = 3;
  t->val[3] = 4;
  CERASTES_CHECK(firstnn(t->val, 4) >= 0); // <- chk
}

void unsorted(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val, 4) && lowest(t->val, 4) >= 0) // <- unsorted
{
  (void)t;
}
