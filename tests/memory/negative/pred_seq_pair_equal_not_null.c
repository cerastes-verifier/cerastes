// expect: error permission @ L57
// mode: c23, c++20
// twin: tests/memory/pred_seq_pair_two_nulls.c
// Pins: 0074 item 10 (S60 (c) `s60_c_equal_not_null_fail.vpr`): `m = n` with `n` not null (the `requires` says so) and no fold: both instances of the invariant name the same non-null node; the pair row `n != m || n == null` fails at the entry and the path ends there; one error, `permission` at the invariant clause (the counted row would fail next, it is not reached)
// Pre-registered from record 0074 (Part B), before any run: one error: `permission` at the invariant line ; corrected after its first run (question 160, test-mutator report 3): the front end warns (#550-D) that `m` is "set but never used" (a warning in a run that reached Silicon fails the test): `if (m == NULL) { abort(); }` added on the declaration's line (line numbers unchanged; `(void)m;` was tried first: C++20 still warned), a test mistake, `n` is not null so the branch is not taken; the expectation is unchanged
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

void spin_equal(struct node *n, int k)
    CERASTES_REQUIRES(nodes(n) && n != NULL && 0 <= k)
    CERASTES_ENSURES(nodes(n))
{
  struct node *m = n; if (m == NULL) { abort(); }
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && nodes(m) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}
