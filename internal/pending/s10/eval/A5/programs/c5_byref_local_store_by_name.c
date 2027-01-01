#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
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

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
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


void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
}

void dispose_ref(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *first = *n;
  nodes_free_all(first);
  *n = NULL;
}

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= 3 && nodes_count(head) <= i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    push(&head, i);
    if (i == 1) {
      head = NULL;
      CERASTES_FOLD(nodes(head));
    }
    ++i;
  }
  dispose_ref(&head);
  return 0;
}
