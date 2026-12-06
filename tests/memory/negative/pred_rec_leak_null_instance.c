// expect: error leak @ L67
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 7 (a null instance held at a function's end is a leak, as VeriFast reports it; the ports unfold it): the second leak row `forperm x [nodes(x)] :: false` sees `nodes(NULL)`
// Pre-registered from record 0070 item 7, before any run; one error: `leak` at the closing brace of `nodes_discard_nil`: the null instance `nodes_nil` returned is not unfolded and not handed back; there is no allocation behind it, so only the predicate row can report it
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
  (void)n;
}  // <- here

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
