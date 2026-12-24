// expect: verified
// expect: native-ok
// mode: c23, c++20
// Written for record 0076 item 23 after Part B2's code (test-mutator-b)
// A list built in a loop: through a local whose address is taken (`push(&head, i)`), and through a link that the caller passes (`push(n, i)`).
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

void push(struct node **n, int value)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = value;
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

// tag::build[]
// A list of `k` nodes, built in a loop and freed: the invariant holds the list that `head` points to, and counts it.
void build(int k)
    CERASTES_REQUIRES(0 <= k)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && nodes_count(head) == i && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    push(&head, i);
    ++i;
  }
  nodes_dispose(head);
}
// end::build[]

// tag::fill[]
// Pushes `k` values onto the list that `*n` points to.
void fill(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && 0 <= k && k < 1000 && nodes_count(*n) < 1000)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + k)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + i && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    push(n, i);
    ++i;
  }
}
// end::fill[]

int main(void)
{
  build(3);

  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  fill(&head, 3);
  nodes_dispose(head);
  return 0;
}
