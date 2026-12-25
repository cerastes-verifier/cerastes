// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a predicate loop over another list that does not name the local: the cell and its instance stay in the frame; `drain` is the program of the flipped pin pred_addr_reject_loop_beside.c
// Pre-registered from record 0076 item 23 before Part B1's code; an outcome is a prediction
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

void drain(struct node *other)
    CERASTES_REQUIRES(nodes(other))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  dispose_ref(&head);
  CERASTES_INVARIANT(nodes(other))
  CERASTES_DECREASES(nodes_count(other))
  while (other != NULL) {
    CERASTES_UNFOLD(nodes(other));
    struct node *next = other->next;
    free(other);
    other = next;
  }
  CERASTES_UNFOLD(nodes(other));
}

void drain_beside(struct node *other)
    CERASTES_REQUIRES(nodes(other))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  CERASTES_INVARIANT(nodes(other))
  CERASTES_DECREASES(nodes_count(other))
  while (other != NULL) {
    CERASTES_UNFOLD(nodes(other));
    struct node *next = other->next;
    free(other);
    other = next;
  }
  CERASTES_CHECK(1 == 2);
  CERASTES_UNFOLD(nodes(other));
  [[maybe_unused]] struct node *first = head;
  CERASTES_CHECK(nodes_count(first) == 1);
  dispose_ref(&head);
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  push(&a, 1);
  drain(a);
  struct node *b = NULL;
  CERASTES_FOLD(nodes(b));
  push(&b, 2);
  drain_beside(b);
  return 0;
}
