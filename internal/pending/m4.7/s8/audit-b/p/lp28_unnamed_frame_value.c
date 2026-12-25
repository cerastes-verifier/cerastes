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

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

void dispose_ref(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *first = *n;
  nodes_dispose(first);
  *n = NULL;
}

void take_first(struct node *n)
    CERASTES_REQUIRES(nodes(n) && n != NULL)
{
  CERASTES_UNFOLD(nodes(n));
  struct node *next = n->next;
  free(n);
  nodes_dispose(next);
}

struct node *make_empty(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  struct node *z = NULL;
  CERASTES_FOLD(nodes(z));
  return z;
}

// the loop does not name n; a callee in the loop gets the list through an alias and frees it; afterwards *n is read as the old value
void g(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && *n != NULL)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  struct node *cur = *n;
  int i = 0;
  CERASTES_INVARIANT(nodes(cur) && 0 <= i && i <= 1 && (i != 0 || cur != NULL))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    take_first(cur);
    cur = make_empty();
    ++i;
  }
  CERASTES_UNFOLD(nodes(cur));
  struct node *first = *n;
  CERASTES_FOLD(nodes(first));
}

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  g(&head);
  dispose_ref(&head);
  return 0;
}
