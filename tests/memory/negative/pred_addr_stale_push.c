// expect: error permission @ L107
// mode: c23, c++20
// twin: tests/memory/pred_addr_list.c
// Pins: hazard 1: a copy of `head` made before a call is read after it: the node is inside the instance
// Pre-registered from record 0076 item 17 before Part N2's code; an outcome is a prediction
// Corrected (question 160): a helper that read the copy with no contract used a pointer without its liveness (0032 item 6)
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

void sink(int v)
{
  (void)v;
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

typedef bool int_predicate(int x);

void nodes_filter(struct node **n, int_predicate *p)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && p != NULL)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)))
    CERASTES_DECREASES(nodes_count(*n))
{
  struct node *node = *n;
  if (node != NULL) {
    CERASTES_UNFOLD(nodes(node));
    bool keep = p(node->value);
    if (keep) {
      nodes_filter(&node->next, p);
      CERASTES_FOLD(nodes(node));
    } else {
      struct node *next = node->next;
      free(node);
      *n = next;
      nodes_filter(n, p);
    }
  }
}

bool neq_20(int x)
{
  return x != 20;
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

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 10);
  struct node *old = head;
  push(&head, 20);
  int stale = old->value;  // <- here
  sink(stale);
  [[maybe_unused]] struct node *first = head;
  CERASTES_CHECK(nodes_count(first) == 2);
  nodes_filter(&head, neq_20);
  CERASTES_UNFOLD(nodes(head));
  if (head != NULL) {
    int v = head->value;
    sink(v);
  }
  CERASTES_FOLD(nodes(head));
  dispose_ref(&head);
  CERASTES_CHECK(head == NULL);
  return 0;
}
