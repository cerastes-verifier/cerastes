// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 4, 5 and 6 (F2): an array member of scalars as the argument of a quantifier in requires and ensures: p->val under owns(*p), reads(*p) and owns(p->val), p->t.val, and a global structure's gt.val under owns(gt) and reads(gt); cerastes_old under the binder, the tie of t->val[0] to the family, the keep fact of reads(*t) (`divided`), and a caller; a caller that passes &s, &w->t and its own pointer to callees whose clauses name a member; `quantified` is F-3's row of struct_array_reject_annotations.c, now a positive
// Pre-registered from record 0082 item 6 (F2), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

struct wrap {
  struct table t;
  int val[2];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool div_ok(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || 100 / a[i] >= 0;
}

CERASTES_PURE bool kept(int i, const int *a, int n, int j)
{
  return !(0 <= i && i < n && i != j) || a[i] == cerastes_old(a[i]);
}

struct table gt;

void quantified(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t) && cerastes_forall(pos_at, t->val, 4))
    CERASTES_ENSURES(cerastes_owns(*t) && cerastes_forall(pos_at, t->val, 4))
{
  (void)t;
}

void fill(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && cerastes_forall(pos_at, t->val, 4) && t->len == 4)
{
  t->val[0] = 1;
  t->val[1] = 2;
  t->val[2] = 3;
  t->val[3] = 4;
  t->len = 4;
}

void fill_values(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(t->val))
    CERASTES_ENSURES(cerastes_owns(t->val) && cerastes_forall(pos_at, t->val, 4))
{
  t->val[0] = 1;
  t->val[1] = 2;
  t->val[2] = 3;
  t->val[3] = 4;
}

int head(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(pos_at, t->val, 4))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r > 0)
{
  return t->val[2];
}

void set_one(struct table *t, int j, int v)
    CERASTES_REQUIRES(cerastes_owns(*t) && 0 <= j && j < 4)
    CERASTES_ENSURES(cerastes_owns(*t) && t->val[j] == v && cerastes_forall(kept, t->val, 4, j))
{
  t->val[j] = v;
}

int divided(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(pos_at, t->val, 4))
    CERASTES_REQUIRES(100 / t->val[0] >= 0)
    CERASTES_ENSURES(r, cerastes_reads(*t) && cerastes_forall(div_ok, t->val, 4) && r == 1)
{
  (void)t;
  return 1;
}

int divided_values(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(t->val) && cerastes_forall(pos_at, t->val, 4))
    CERASTES_REQUIRES(100 / t->val[3] >= 0)
    CERASTES_ENSURES(r, cerastes_reads(t->val) && cerastes_forall(div_ok, t->val, 4) && r == 1)
{
  (void)t;
  return 1;
}

int wrapped(const struct wrap *w)
    CERASTES_REQUIRES(cerastes_reads(*w))
    CERASTES_REQUIRES(cerastes_forall(pos_at, w->t.val, 4) && cerastes_forall(pos_at, w->val, 2))
    CERASTES_ENSURES(r, cerastes_reads(*w) && r > 0)
{
  return w->t.val[1] + 0 * w->val[0];
}

void fill_global(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(cerastes_owns(gt) && cerastes_forall(pos_at, gt.val, 4))
{
  gt.val[0] = 1;
  gt.val[1] = 2;
  gt.val[2] = 3;
  gt.val[3] = 4;
}

int head_global(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(pos_at, gt.val, 4))
    CERASTES_ENSURES(r, cerastes_reads(gt) && r > 0)
{
  return gt.val[3];
}

int use(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(r, cerastes_owns(*t) && r == 9)
{
  fill(t);
  int v = head(t);
  CERASTES_CHECK(v > 0);
  (void)v;
  set_one(t, 1, 9);
  CERASTES_CHECK(t->val[0] > 0);
  return t->val[1];
}

int use_local(void)
    CERASTES_ENSURES(r, r > 0)
{
  struct table s = {0, {0, 0, 0, 0}};
  fill(&s);
  return head(&s);
}

int use_inner(struct wrap *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(r, cerastes_owns(*w) && r > 0)
{
  fill(&w->t);
  return head(&w->t);
}

int use_global(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(r, cerastes_owns(gt) && r > 0)
{
  fill_global();
  return head_global();
}
