// expect: error permission @ L46
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 4 (the return's liveness row `a != null ==> perm(lvloc(block_of(a)).lv) == write`, non-null side) and item 5; the null side is vacuous (`nodes_nil` returns null with no liveness cell)
// Pre-registered from record 0070 items 4 and 5, before any run; one error: `permission` at the `return n;`: `keep(n)` borrowed (and kept) a fraction of the new node's liveness cell, so the instance is held but its liveness cell is not whole; the fold's rows hold (a fold has no liveness row)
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

void keep(struct node *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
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
  keep(n);
  CERASTES_FOLD(nodes(n));
  return n;  // <- here
}

struct node *nodes_tail(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(n));
    return n;
  }
  struct node *next = n->next;
  free(n);
  return next;
}

void nodes_pass(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
}

void nodes_discard_nil(void)
{
  struct node *n = nodes_nil();
  CERASTES_UNFOLD(nodes(n));
  (void)n;
}

struct node *nodes_demo(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *a = nodes_nil();
  nodes_pass(a);
  struct node *b = nodes_cons(a, 1);
  nodes_pass(b);
  struct node *c = nodes_cons(b, 2);
  struct node *d = nodes_tail(c);
  return d;
}
