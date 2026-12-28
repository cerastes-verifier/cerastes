// expect: error precondition @ L62
// expect: error precondition @ L73
// expect: error precondition @ L79
// expect: error postcondition @ L90
// expect: error postcondition @ L98
// expect: error permission @ L101
// expect: error permission @ L107
// expect: error permission @ L115
// expect: error permission @ L123
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0082 items 4 and 6 (F2) twin, one fault per function: `unfilled`, `unfilled_global` and `unfilled_local` (which passes &s) call with one element 0, `fill_zero` leaves a zero element behind its quantified ensures, `write_two` changes val[2] while its ensures claims every element but val[1] keeps its old value, `no_atom` quantifies over t->val with no atom, `other_structure` holds only a structure of another type with the same layout, `same_type` holds another structure of the same type, `past` names one element more than the member has
// Pre-registered from record 0082 item 6 (F2), before the code
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

struct other {
  int len;
  int val[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool kept(int i, const int *a, int n, int j)
{
  return !(0 <= i && i < n && i != j) || a[i] == cerastes_old(a[i]);
}

struct table gt;

int head(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(pos_at, t->val, 4))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r > 0)
{
  return t->val[2];
}

int head_global(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(pos_at, gt.val, 4))
    CERASTES_ENSURES(r, cerastes_reads(gt) && r > 0)
{
  return gt.val[3];
}

int unfilled(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(r, cerastes_owns(*t))
{
  t->val[0] = 0;
  t->val[1] = 2;
  t->val[2] = 3;
  t->val[3] = 4;
  t->len = 4;
  return head(t); // <- pre
}

int unfilled_global(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(r, cerastes_owns(gt))
{
  gt.val[0] = 0;
  gt.val[1] = 2;
  gt.val[2] = 3;
  gt.val[3] = 4;
  return head_global(); // <- preg
}

int unfilled_local(void)
{
  struct table s = {4, {1, 0, 3, 4}};
  return head(&s); // <- prel
}

void fill_zero(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && cerastes_forall(pos_at, t->val, 4))
{
  t->val[0] = 1;
  t->val[1] = 2;
  t->val[2] = 0;
  t->val[3] = 4;
} // <- post

void write_two(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && cerastes_forall(kept, t->val, 4, 1))
{
  t->val[1] = 1;
  t->val[2] = 2;
} // <- old

void no_atom(const struct table *t)
    CERASTES_REQUIRES(cerastes_forall(pos_at, t->val, 4)) // <- noatom
{

}

void other_structure(const struct table *t, const struct other *o)
    CERASTES_REQUIRES(cerastes_reads(*o) && cerastes_forall(pos_at, t->val, 4)) // <- other
    CERASTES_ENSURES(cerastes_reads(*o))
{

  (void)o;
}

void same_type(const struct table *t, const struct table *u)
    CERASTES_REQUIRES(cerastes_reads(*u) && cerastes_forall(pos_at, t->val, 4)) // <- same
    CERASTES_ENSURES(cerastes_reads(*u))
{

  (void)u;
}

void past(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(pos_at, t->val, 5)) // <- past
    CERASTES_ENSURES(cerastes_reads(*t))
{
  (void)t;
}
