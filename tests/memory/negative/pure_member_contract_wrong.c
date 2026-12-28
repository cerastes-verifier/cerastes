// expect: error precondition @ L35
// expect: error postcondition @ L42
// expect: error permission @ L46
// expect: error permission @ L52
// mode: c23, c++20
// twin: tests/memory/pure_member_contract.c
// Pins: 0082 items 6 and 10 (F2) twin: `negative_head` calls with val[0] == -1, `wrong_element` returns val[1] where the ensures names first(t->val, 4), `no_atom` applies first to t->val without an atom on *t, `past` passes a count one more than the member has
// Pre-registered from record 0082 items 6 and 10 (F2), before the code
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

int head(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && first(t->val, 4) >= 0)
    CERASTES_ENSURES(r, cerastes_reads(*t) && r >= 0)
{
  return t->val[0];
}

int negative_head(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(r, cerastes_owns(*t))
{
  t->val[0] = -1;
  return head(t); // <- pre
}

int wrong_element(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == first(t->val, 4))
{
  return t->val[1]; // <- post
}

void no_atom(const struct table *t)
    CERASTES_REQUIRES(first(t->val, 4) >= 0) // <- noatom
{

}

void past(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && first(t->val, 5) >= 0) // <- past
{
  (void)t;
}
