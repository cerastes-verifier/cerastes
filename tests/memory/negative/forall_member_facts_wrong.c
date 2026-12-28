// expect: error division-by-zero @ L50
// expect: error division-by-zero @ L74
// expect: error division-by-zero @ L84
// expect: error division-by-zero @ L93
// expect: error division-by-zero @ L102
// expect: error division-by-zero @ L111
// expect: error division-by-zero @ L119
// expect: error division-by-zero @ L129
// expect: error division-by-zero @ L136
// expect: error division-by-zero @ L60
// expect: error division-by-zero @ L70
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0082 item 5 (F2) twin: an obligation that holds only if two arrays were one family: p[1].val[0] and p->val[0] (`second_element`, the worst case: read as the member numbers without the index, p[1].val[0] would be tied to the family of p->val), q->val and p->val of two elements of one block (`next_element`: no fact between two member roots), an application over p->val kept over a call under owns (`application_keeps_nothing`: a function without a body, so that f__wf alone stands), p->val and q->val, w->t.val and w->val both ways (two root paths), a global structure's gt.val beside a parameter's p->val and beside gu.val, a formal array beside a member (the member's number would be the formal's number); owns(*p) keeps nothing over the call; reads(p->len) keeps nothing of val (item 5 (d))
// Pre-registered from record 0082 item 5 (F2), before the code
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

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

struct table gt;
struct table gu;

int second_element(const struct table *p, const struct table *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && q == p && cerastes_reads_range(q + 1, 1) && cerastes_forall(pos_at, p->val, 4))
    CERASTES_REQUIRES(100 / p[1].val[0] >= 0) // <- second
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads_range(q + 1, 1) && r == 1)
{
  (void)p;
  (void)q;
  return 1;
}

int next_element(const struct table *p, const struct table *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && q == p + 1 && cerastes_forall(pos_at, p->val, 4))
    CERASTES_REQUIRES(100 / q->val[0] >= 0) // <- next
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == 1)
{
  (void)p;
  (void)q;
  return 1;
}

void application_keeps_nothing(struct table *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && first(p->val, 4) >= 1)
    CERASTES_ENSURES(cerastes_owns(*p) && 100 / first(p->val, 4) >= 0); // <- appkeep

int two_pointers(const struct table *p, const struct table *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && cerastes_forall(pos_at, p->val, 4))
    CERASTES_REQUIRES(100 / q->val[0] >= 0) // <- two
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == 1)
{
  (void)p;
  (void)q;
  return 1;
}

int inner_to_outer(const struct wrap *w)
    CERASTES_REQUIRES(cerastes_reads(*w) && cerastes_forall(pos_at, w->t.val, 4))
    CERASTES_REQUIRES(100 / w->val[0] >= 0) // <- nested
    CERASTES_ENSURES(r, cerastes_reads(*w) && r == 1)
{
  (void)w;
  return 1;
}

int outer_to_inner(const struct wrap *w)
    CERASTES_REQUIRES(cerastes_reads(*w) && cerastes_forall(pos_at, w->val, 2))
    CERASTES_REQUIRES(100 / w->t.val[0] >= 0) // <- nestedr
    CERASTES_ENSURES(r, cerastes_reads(*w) && r == 1)
{
  (void)w;
  return 1;
}

int global_beside_parameter(const struct table *p)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_reads(*p) && cerastes_forall(pos_at, p->val, 4))
    CERASTES_REQUIRES(100 / gt.val[0] >= 0) // <- gparam
    CERASTES_ENSURES(r, cerastes_reads(gt) && cerastes_reads(*p) && r == 1)
{
  (void)p;
  return 1;
}

int two_globals(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_reads(gu) && cerastes_forall(pos_at, gt.val, 4))
    CERASTES_REQUIRES(100 / gu.val[0] >= 0) // <- gtwo
    CERASTES_ENSURES(r, cerastes_reads(gt) && cerastes_reads(gu) && r == 1)
{
  return 1;
}

int formal_beside_member(const struct table *p, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads_range(a, 4) && cerastes_forall(pos_at, a, 4))
    CERASTES_REQUIRES(100 / p->val[0] >= 0) // <- formal
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads_range(a, 4) && r == 1)
{
  (void)p;
  (void)a;
  return 1;
}

void owns_keeps_nothing(struct table *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_forall(pos_at, p->val, 4))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_forall(div_ok, p->val, 4)) // <- owns
{
  (void)p;
}

void len_keeps_no_value(struct table *p)
    CERASTES_REQUIRES(cerastes_reads(p->len) && cerastes_owns(p->val) && cerastes_forall(pos_at, p->val, 4))
    CERASTES_ENSURES(cerastes_reads(p->len) && cerastes_owns(p->val) && cerastes_forall(div_ok, p->val, 4)) // <- lenonly
{
  (void)p;
}
