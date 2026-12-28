// expect: rejected cerastes-unsupported_annotation @ L69
// expect: rejected cerastes-unsupported_annotation @ L75
// expect: rejected cerastes-unsupported_annotation @ L81
// expect: rejected cerastes-unsupported_annotation @ L86
// expect: rejected cerastes-unsupported_annotation @ L93
// expect: rejected cerastes-unsupported_expression @ L98
// expect: rejected cerastes-unsupported_expression @ L103
// expect: rejected cerastes-unsupported_annotation @ L108
// expect: rejected cerastes-unsupported_annotation @ L114
// expect: rejected cerastes-unsupported_annotation @ L118
// expect: rejected cerastes-unsupported_annotation @ L125
// expect: rejected cerastes-unsupported_annotation @ L131
// expect: rejected cerastes-unsupported_annotation @ L135
// expect: rejected cerastes-unsupported_expression @ L141
// expect: rejected cerastes-unsupported_annotation @ L147
// expect: rejected cerastes-unsupported_annotation @ L152
// expect: rejected cerastes-unsupported_expression @ L157
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0082 items 1 and 6 (F2), M8, one refused form per function: a loaded pointer's member (h->q->val), the result's member (r->val), a by-value parameter's member in a contract, a member of an element (v[1].val in a contract and in a check, p[0].val), val + 1 and &val[0], a member array of structures, a member of a `const` structure (in a check and in a contract) and of a `const` or `static const` local, a member in a `pure` function's own contract (quantifier and application), `*a` of a member argument, a conditional of two members
// Pre-registered from record 0082 item 6 (F2), before the code: the tags and lines of today's refusals
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct table {
  int len;
  int val[4];
};

struct holder {
  struct table *q;
};

struct stack {
  int top;
  struct P items[2];
};

static const struct table ct = {4, {1, 2, 3, 4}};
struct table gt;

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool x_nonneg(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x >= 0;
}

CERASTES_PURE bool star(int i, const int *a)
{
  return !(i == 0) || *a > 0;
}

CERASTES_PURE int first(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

void loaded(const struct holder *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_reads(h->q) && cerastes_forall(nonneg, h->q->val, 4)) // <- loaded
{
}

struct table *get(struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(r, r == t && cerastes_reads(*r) && cerastes_forall(nonneg, r->val, 4)) // <- result
{
  return t;
}

void by_value(struct table s)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s.val, 4)) // <- byval
{
}

void element_in_contract(const struct table *v)
    CERASTES_REQUIRES(cerastes_reads(*v) && cerastes_forall(nonneg, v[1].val, 4)) // <- elemc
{
}

int element_in_check(void)
{
  struct table v[2] = {{4, {1, 2, 3, 4}}, {4, {1, 2, 3, 4}}};
  CERASTES_CHECK(cerastes_forall(nonneg, v[1].val, 4)); // <- elemk
  return v[0].len;
}

void plus_one(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val + 1, 3)) // <- plus
{
}

void address_of_element(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, &t->val[0], 4)) // <- amp
{
}

void structure_array(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_forall(x_nonneg, s->items, 2)) // <- structs
{
}

void const_member_check(void)
{
  CERASTES_CHECK(cerastes_forall(nonneg, ct.val, 4)); // <- constk
}

void const_member_contract(void)
    CERASTES_REQUIRES(cerastes_forall(nonneg, ct.val, 4)) // <- constc
{
}

void const_local(void)
{
  const struct table s = {4, {1, 2, 3, 4}};
  CERASTES_CHECK(cerastes_forall(nonneg, s.val, 4)); // <- constl
}

void static_const_local(void)
{
  static const struct table s = {4, {1, 2, 3, 4}};
  CERASTES_CHECK(cerastes_forall(nonneg, s.val, 4)); // <- constsl
}

CERASTES_PURE int pure_quantified(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(nonneg, gt.val, 4)) // <- pureq
{
  return 0;
}

CERASTES_PURE int pure_applied(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && first(gt.val, 4) >= 0) // <- purea
{
  return 0;
}

void deref(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(star, t->val)) // <- deref
{
}

void first_element(const struct table *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(nonneg, p[0].val, 4)) // <- first
{
}

void conditional(const struct table *p, const struct table *q, int c)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && cerastes_forall(nonneg, c ? p->val : q->val, 4)) // <- cond
{
}
