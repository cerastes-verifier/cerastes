// expect: error check @ L90
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8: a wrong value at the caller; after two pops the list is empty, so `nodes_is_empty` returns true and `!g` is false
// Pre-registered from record 0070 items 8 and 3, before any run; one error: `check` at the false claim (the framing and the preconditions of every call hold; `nodes_dispose_empty(f)` after it is fine: the claim, once failed, is assumed)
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

struct node *nodes_pop(struct node *n)
    CERASTES_REQUIRES(nodes(n) && 0 < nodes_count(n))
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) - 1)
{
  CERASTES_UNFOLD(nodes(n));
  struct node *next = n->next;
  free(n);
  return next;
}

bool nodes_is_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) && r == (nodes_count(n) == 0))
{
  CERASTES_UNFOLD(nodes(n));
  bool result = n == NULL;
  CERASTES_FOLD(nodes(n));
  return result;
}

void nodes_dispose_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) == 0)
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    abort();
  }
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 10);
  struct node *c = nodes_cons(b, 20);
  bool e = nodes_is_empty(c);
  CERASTES_CHECK(!e);
  struct node *d = nodes_pop(c);
  struct node *f = nodes_pop(d);
  bool g = nodes_is_empty(f);
  CERASTES_CHECK(!g);  // <- here
  nodes_dispose_empty(f);
  (void)e;
  (void)g;
  return 0;
}
