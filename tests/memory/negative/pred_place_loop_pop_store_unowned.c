// expect: error permission @ L83
// expect: error permission @ L83
// mode: c23, c++20
// twin: tests/memory/pred_place_loop_pop.c
// Pins: the body stores a pointer whose list the function does not hold: the separation row and the held row
// Pre-registered from record 0076 item 23 before Part B2's code; an outcome is a prediction
// Corrected (question 160): the stored pointer is the result of a call, not a second parameter: a pointer the loop uses that is no holder refuses the loop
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

struct node *unowned(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_live(r));

void drop_some(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k && *n != NULL) {
    struct node *first = *n;
    nodes_dispose(first);
    *n = unowned();
    ++i;
  }  // <- here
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
