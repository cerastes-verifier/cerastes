// expect: error permission @ L77
// expect: error permission @ L79
// mode: c23, c++20
// twin: tests/memory/pred_addr_loop_assign.c
// Pins: a stale copy of the cell after the store: the call consumed its instance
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

struct node *push_val(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && nodes_count(r) == cerastes_old_value(nodes_count(n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  node->next = n;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  return node;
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

void build(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && nodes_count(head) == i && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *old = head;
    head = push_val(head, i);
    nodes_dispose(old);  // <- here
    ++i;
  }  // <- here
  [[maybe_unused]] struct node *first = head;
  CERASTES_CHECK(nodes_count(first) == k);
  dispose_ref(&head);
}

int main(void)
{
  build(3);
  return 0;
}
