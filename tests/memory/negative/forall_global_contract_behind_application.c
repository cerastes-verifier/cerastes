// expect: error permission @ L30
// expect: error permission @ L37
// expect: error permission @ L44
// expect: error permission @ L51
// mode: c23, c++20
// twin: tests/memory/forall_global_contract.c
// Pins: 0082 item 5 (F3), found by Audit ML: the framing row of a quantifier stands behind an application of a pure function in the same clause (`first(g, 4) > 0 && forall(pos, g, 5)`), and is still asked: five elements of an array of four. Both orders of the two conjuncts, and the same over a member array (`t->val`, items 6 and 10, F2)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool pos(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

struct table {
  int len;
  int val[4];
};

int g[4];

int past(void)
    CERASTES_REQUIRES(cerastes_reads(g) && first(g, 4) > 0 && cerastes_forall(pos, g, 5)) // <- past
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{
  return g[1];
}

int past2(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos, g, 5) && first(g, 4) > 0) // <- past2
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{
  return g[1];
}

int past_member(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && first(t->val, 4) > 0 && cerastes_forall(pos, t->val, 5)) // <- member
    CERASTES_ENSURES(r, cerastes_reads(*t) && r > 0)
{
  return t->val[1];
}

int past_member2(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(pos, t->val, 5) && first(t->val, 4) > 0) // <- member2
    CERASTES_ENSURES(r, cerastes_reads(*t) && r > 0)
{
  return t->val[1];
}
