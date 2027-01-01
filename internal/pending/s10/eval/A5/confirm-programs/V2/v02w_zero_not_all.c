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

CERASTES_PURE int zero(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 1 : (n->value == 0 ? zero(n->next) : 0));
}

void touch(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 5;
}

void walk(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head) && zero(head) == 1)
{
  struct node *n = head;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS(zero(n) == 1, cerastes_whole(zero(n)) == 1)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    if (n->value != 2) {
      n->value = 0;
    }
    n = n->next;
  }
  CERASTES_UNFOLD(nodes(n));
  CERASTES_FOLD(nodes(n));
}

int first(struct node *h)
    CERASTES_REQUIRES(nodes(h) && h != NULL && zero(h) == 1)
    CERASTES_ENSURES(r, nodes(h) && r == 0)
{
  CERASTES_UNFOLD(nodes(h));
  int v = h->value;
  CERASTES_FOLD(nodes(h));
  return v;
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *h = nodes_cons(a, 1);
  h = nodes_cons(h, 2);
  h = nodes_cons(h, 3);
  walk(h);
  int v = first(h);
  v = 1 / (v == 0);
  nodes_free_all(h);
  return 0;
}
