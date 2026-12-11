// expect: error leak @ L65
// mode: c23, c++20
// twin: tests/memory/pred_seq_pair_two_nulls.c
// Pins: 0074 item 10 as amended (the back edge's leak bound counts the pair as the held row does): the loop of pred_seq_pair_two_nulls.c carries two null `nodes` instances (the counted pair, `a == b == NULL`, two units) and its body folds a THIRD one (`CERASTES_FOLD(nodes(NULL))`) that nothing consumes: at the back edge three units are held where the leak bound `perm <= (a == b ? 2 * write : write)` allows two; one error, `leak` at the body's closing brace (the line of audit B's probe p8a_stray_in_body.c, a non-pair version); the self-test twin of this row is the il-analyst's case for the amended bound
// Pre-registered from record 0074 item 10 as amended and audit B's probes p8a/p12 (read in build/m4.5f3/s2/audit-b/a3), before any run: one error: `leak` ("an iteration of this loop may end while it still holds a `nodes` that the loop does not carry to the next iteration") at the closing brace of the loop body, L65; UNSURE: the message text of the counted pair's leak row on b3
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

void spin_nulls(int k)
    CERASTES_REQUIRES(0 <= k)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  if (a != NULL || b != NULL) {
    abort();
  }
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    CERASTES_FOLD(nodes(NULL));
    i++;
  }
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(b));
}
