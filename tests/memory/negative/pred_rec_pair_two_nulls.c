// expect: error permission @ L66
// mode: c23, c++20
// twin: tests/memory/pred_rec_pair.c
// Pins: 0070 item 4 (home M8: two null instances of one predicate at one call or in one invariant are a false alarm of the strict `a != b` row; `nodes(NULL)` twice is feasible and sound, but the row cannot tell it from one instance named twice; fail closed, as the unguarded liveness line would have made it infeasible, trap 2)
// Pre-registered from record 0070 item 4 (home M8), before any run (question-160 correction after the first run: `nodes_pair` states `a != b` in its `requires`, since its own return applies the strict pair row to two instances that may both be null); one error: `permission` at `nodes_pair(a, b)`: both are null instances of `nodes`; PINNED FALSE ALARM, a later row (M8) may accept it and re-expect this test (owner decision)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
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

void nodes_pair(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}

struct node *nodes_companion(struct node *a)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_ENSURES(r, nodes(a) && nodes(r))
{
  (void)a;
  struct node *e = nodes_nil();
  struct node *d = nodes_cons(e, 0);
  return d;
}

struct node *nodes_pair_mixed(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *a = nodes_nil();
  struct node *e = nodes_nil();
  struct node *b = nodes_nil();
  nodes_pair(a, b);  // <- here
  nodes_pair(b, a);
  CERASTES_UNFOLD(nodes(a));
  return b;
}
