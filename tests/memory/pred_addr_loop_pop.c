// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two loops one after the other over one local; the second reads `head` in its condition and pops by hand (`unfold`, `free`, `head = next`)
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

void build_and_drain(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= k && nodes_count(head) == i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    push(&head, i);
    ++i;
  }
  int j = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= j && j <= k)
  CERASTES_DECREASES(k - j)
  while (j < k && head != NULL) {
    CERASTES_UNFOLD(nodes(head));
    struct node *next = head->next;
    free(head);
    head = next;
    ++j;
  }
  dispose_ref(&head);
}

int main(void)
{
  build_and_drain(3);
  return 0;
}
