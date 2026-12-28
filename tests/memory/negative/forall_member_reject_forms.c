// expect: rejected cerastes-unsupported_annotation @ L42
// expect: rejected cerastes-unsupported_expression @ L47
// expect: rejected cerastes-unsupported_annotation @ L52
// expect: rejected cerastes-unsupported_annotation @ L79
// expect: rejected cerastes-unsupported_annotation @ L86
// expect: rejected cerastes-unsupported_annotation @ L96
// expect: rejected cerastes-unsupported_annotation @ L129
// expect: rejected cerastes-forall_argument_mismatch @ L144
// expect: rejected cerastes-unsupported_annotation @ L154
// expect: rejected cerastes-unsupported_annotation @ L163
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0082 items 1, 6 and 9 (F2), M8, one refused form per function: an array member declared `const` (refused at the argument since S15 Part M, question 1550), `(int *)` of the member, a function-pointer type whose contract quantifies over a member, a getter at a member, a member in a `do ... while (0)` invariant, a callee whose quantified clause reads `a[0]` applied in a `check` (an unindexed read in a check: question 259), and a quantifier in `CERASTES_KEEPS`; and items 1 and 6, three arguments more: a member array of rows (its type is not the parameter's), a member through a pointer variable whose address is taken and through a global pointer. Pre-registered from record 0082 item 6 and its "Session 4" (F2), before the code was run on the first seven; the last three rows are as the run gave them
#include <cerastes.h>
#include <stddef.h>
struct table {
  int len;
  int val[4];
};
struct fixed {
  int len;
  const int val[4]; // <- constm
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool from_first(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[0] <= a[i];
}

CERASTES_PURE int lowest(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(from_first, a, n))
{
  return a[0];
}

void const_member(const struct fixed *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(nonneg, p->val, 4))
{
}

void cast_member(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, (int *)t->val, 4)) // <- cast
{
}

typedef void takes_fn(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val, 4)); // <- fnty

void takes(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val, 4))
{
  (void)t;
}

void through_pointer(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(nonneg, t->val, 4))
{
  takes_fn *f = takes;
  f(t);
}

CERASTES_PREDICATE bool cell(int *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE int get(int *h)
    CERASTES_REQUIRES(cell(h))
{
  return cerastes_unfolding(cell(h), *h);
}

void use_get(struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && get(t->val) == 1) // <- getter
{
}

int once(void)
{
  struct table s = {4, {1, 2, 3, 4}};
  CERASTES_INVARIANT(cerastes_forall(nonneg, s.val, 4)) // <- once
  do {
    s.len = 4;
  } while (0); return s.len;
}

void at_check(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  CERASTES_CHECK(lowest(t->val, 4) >= 0); // <- atcheck
}

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 2147483647)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < 2147483647);
}

struct table gt;

int walk(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && 0 <= r)
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= 2147483647 - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(cerastes_forall(nonneg, gt.val, 4), true) // <- keeps
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}

struct grid {
  int len;
  int m[2][2];
};

void member_rows(const struct grid *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(nonneg, p->m, 4)) // <- rows
{
}

void addressed_variable(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  struct table *q = t;
  [[maybe_unused]] struct table **pq = &q;
  CERASTES_CHECK(cerastes_forall(nonneg, q->val, 4)); // <- addressed
}

struct table *gp;

void global_pointer(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(*gp))
    CERASTES_ENSURES(cerastes_owns(gp) && cerastes_owns(*gp))
{
  CERASTES_CHECK(cerastes_forall(nonneg, gp->val, 4)); // <- globalptr
}
