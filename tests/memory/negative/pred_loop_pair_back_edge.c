// expect: error permission @ L76
// mode: c23, c++20
// twin: tests/memory/pred_loop_pair.c
// Pins: 0070 item 10 (the pair row at the back edge): the invariant's instances are over `a` and the local `c`, which starts as `b` (so `a != c` holds on entry) and the body assigns `c = a`; one error, `permission` at the invariant clause (where the instance rows stand at the back edge too, il-analyst's first run). Rewritten before the timed run: the first version assigned the parameter `b`, whose `ensures nodes(b)` names the entry value, so a second error stood at the function's closing brace. The old instance `nodes(old c)` that nothing carries any longer would also be a leak row (`forperm x == a || x == c`) if the path continued past the pair row
// Pre-registered from record 0070 item 10, before any run; one error: `permission` at the body's closing brace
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

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

void spin_back(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && 0 <= k)
    CERASTES_ENSURES(nodes(a))
{
  struct node *c = b;
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(c) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    c = a;
    i++;
  }  // <- here
  nodes_free_all(c);
}
