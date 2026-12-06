// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0070 items 1, 3, 4 and 6, before any run; verifies in both modes (replaces the retired predicate_list_node_rejected.c)
// A list node: a predicate over a structure with a pointer member, the null guard, one nested instance of the predicate itself; functions that push and pop and a caller that builds a list and shortens it.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_push(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
    CERASTES_ENSURES(r, nodes(r))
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
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(n));
    return n;
  }
  struct node *rest = n->next;
  free(n);
  return rest;
}

struct node *two_then_one(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *l = NULL;
  CERASTES_FOLD(nodes(l));
  l = nodes_push(l, 1);
  l = nodes_push(l, 2);
  return nodes_pop(l);
}
// end::source[]
