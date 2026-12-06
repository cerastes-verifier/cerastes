// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 1 (two value clauses, a constant on the left of one, a constant bound that is not INT_MAX): `nodes` holds only if `0 <= nodes_count(n->next) && nodes_count(n->next) < 2`, the getter states `0 <= r && r <= 2`, `nodes_cons` needs `nodes_count(rest) < 2`; two nodes are built and taken apart
// Pre-registered from record 0070 items 1, 3, 6 and 8, before any run; verifies in both modes: each clause of the predicate is one `fold` row and both hold at the fold in `nodes_cons` (the first by the getter's `ensures`, the second by the `requires`), the getter's `ensures` `r <= 2` follows from the clauses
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
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && 0 <= nodes_count(n->next) && nodes_count(n->next) < 2);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < 2)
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
  struct node *d = nodes_pop(c);
  struct node *f = nodes_pop(d);
  nodes_dispose_empty(f);
  return 0;
}
