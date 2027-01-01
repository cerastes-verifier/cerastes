#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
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

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

int peek(struct node *h)
    CERASTES_REQUIRES(nodes(h) && h != NULL)
    CERASTES_ENSURES(r, nodes(h))
{
  int v = 0;
  do {
    CERASTES_UNFOLD(nodes(h));
    v = h->value;
    if (v == 3) {
      nodes_free_all(h->next);
      h->value = 4;
      break;
    }
    CERASTES_FOLD(nodes(h));
  } while (0);
  return v;
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *h = nodes_cons(a, 1);
  h = nodes_cons(h, 2);
  h = nodes_cons(h, 3);
  int v = peek(h);
  (void)v;
  nodes_free_all(h);
  return 0;
}
