// expect: error termination @ L55
// mode: c23, c++20
// twin: tests/memory/pred_loop_nodes_dispose.c
// Pins: 0070 item 12 (the plugin checks the measure decreases): each iteration unfolds `nodes(n)` and folds it again and leaves `n` as it was; the instance and the rows of item 10 hold, `nodes_count(n)` is unchanged, so `termination` at the loop's `decreases` clause
// Pre-registered from record 0070 item 12, before any run; one error: `termination` at the `decreases` line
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
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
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

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    CERASTES_FOLD(nodes(n));
  }
  CERASTES_UNFOLD(nodes(n));
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 1);
  struct node *c = nodes_cons(b, 2);
  nodes_free_all(c);
  return 0;
}
