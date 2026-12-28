// expect: error permission @ L27
// expect: error postcondition @ L43
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 item 11 (F2), the carrier of a member array's part inside the quantifier of a pointer that the contract ties to it (the lint judges no such test): `wide` names five elements of the four that t->val has, a clause true of the dummy value 0 (a test without the member's bounds would lose this row); `after` ensures a clause over that pointer which the -1 it writes into t->val breaks (a narrower test would read the dummy and lose it)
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

CERASTES_PURE bool same(const int *a, const int *b)
    CERASTES_REQUIRES(cerastes_reads_range(b, 1))
    CERASTES_ENSURES(r, r == (a == b))
{
  return a == b && b[0] <= 2147483647;
}

void wide(const struct table *t, const int *p)
    CERASTES_REQUIRES(cerastes_reads(*t) && same(p, t->val) && cerastes_forall(nonneg, p, 5)) // <- wide
    CERASTES_ENSURES(cerastes_reads(*t))
{
  (void)t;
  (void)p;
}

void after(struct table *t, const int *p)
    CERASTES_REQUIRES(cerastes_owns(*t) && same(p, t->val))
    CERASTES_ENSURES(cerastes_owns(*t) && cerastes_forall(nonneg, p, 4))
{
  t->val[0] = 1;
  t->val[1] = -1;
  t->val[2] = 3;
  t->val[3] = 4;
  (void)p;
} // <- post
