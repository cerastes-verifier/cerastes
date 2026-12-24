// expect: error check @ L83
// mode: c23, c++20
// twin: tests/memory/pred_arg_push_address.c
// Pins: record 0076 item 20: `push(&other, other == NULL)` reads the cell before the call writes it: the value pushed is 1, not the 0 the comparison has afterwards
// Pre-registered from record 0076 item 20 before Part A's code (session 6); an outcome is a prediction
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

CERASTES_PURE int nodes_first(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX && -10 <= v && v <= 10)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1 && nodes_first(*n) == v)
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

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, head == NULL ? 5 : 6);
  [[maybe_unused]] struct node *one = head;
  CERASTES_CHECK(nodes_first(one) == 5);
  push(&head, -1);
  [[maybe_unused]] struct node *two = head;
  CERASTES_CHECK(nodes_first(two) == -1);
  int k = 3;
  push(&head, k + 1);
  [[maybe_unused]] struct node *three = head;
  CERASTES_CHECK(nodes_first(three) == 4);
  CERASTES_CHECK(nodes_count(three) == 3);
  nodes_dispose(head);
  struct node *other = NULL;
  CERASTES_FOLD(nodes(other));
  push(&other, other == NULL);
  [[maybe_unused]] struct node *four = other;
  CERASTES_CHECK(nodes_first(four) == 0);  // <- here
  nodes_dispose(other);
  return 0;
}
