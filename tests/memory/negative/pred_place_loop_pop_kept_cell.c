// expect: error permission @ L80
// mode: c23, c++20
// twin: tests/memory/pred_place_loop_pop.c
// Pins: a callee kept the cell before the loop: the framing row of the instance's argument, and the rows of `owns(*n)` and of the unit
// Pre-registered from record 0076 item 23 before Part B2's code; an outcome is a prediction
// Corrected (question 160): one line, not two: the framing row ends the path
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

void take(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
{
  struct node *first = *n;
  nodes_dispose(first);
}

void drop_some(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  int i = 0;
  take(n);
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k && *n != NULL) {
    struct node *first = *n;
    CERASTES_UNFOLD(nodes(first));
    *n = first->next;
    free(first);
    ++i;
  }
}

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  drop_some(&head, 1);
  dispose_ref(&head);
  return 0;
}
