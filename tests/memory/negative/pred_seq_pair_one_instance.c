// expect: error permission @ L57
// mode: c23, c++20
// twin: tests/memory/pred_seq_pair_two_nulls.c
// Pins: 0074 item 10 (S60 (c) `s60_c_one_instance_fail.vpr`): one `nodes(NULL)` is held and the invariant names it twice (`b = a`, both null): the pair row `a != b || a == null` holds, the counted held row (`perm(nodes(b)) >= 2 * write` when `a == b`) fails at the entry; one error, `permission` at the invariant clause (the same C line as the pair row's: the message tells them apart, the harness does not)
// Pre-registered from record 0074 (Part B), before any run: one error: `permission` at the invariant line ; corrected after its first run (question 160, test-mutator report 3): the front end warns (#550-D) that `b` is "set but never used": `if (b != NULL) { abort(); }` added on the declaration's line (line numbers unchanged; `(void)b;` was tried first: C++20 still warned), a test mistake, `b == a == NULL` so the branch is not taken; the expectation is unchanged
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

void spin_one(int k)
    CERASTES_REQUIRES(0 <= k)
{
  struct node *a = nodes_nil();
  struct node *b = a; if (b != NULL) { abort(); }
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
  CERASTES_UNFOLD(nodes(a));
}
