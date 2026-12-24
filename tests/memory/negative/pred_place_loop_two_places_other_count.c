// expect: error postcondition @ L79
// mode: c23, c++20
// twin: tests/memory/pred_place_loop_two_places.c
// Pins: the list the loop does not name did not grow
// Pre-registered from record 0076 item 23 before Part B2's code; an outcome is a prediction
// Corrected (question 160): the count of `*b` is bounded: its `+ 1` in the `ensures` could overflow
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

void fill_first(struct node **a, struct node **b, int k)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= k && k < 1000 && nodes_count(*a) < 1000 && nodes_count(*b) < 1000)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && nodes_count(*b) == cerastes_old_value(nodes_count(*b)) + 1)
{
  (void)b;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*a) && nodes(*a) && 0 <= i && i <= k && nodes_count(*a) == cerastes_old_value(nodes_count(*a)) + i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    push(a, i);
    ++i;
  }
}  // <- here

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *b = NULL;
  CERASTES_FOLD(nodes(b));
  push(&b, 1);
  fill_first(&a, &b, 2);
  dispose_ref(&a);
  dispose_ref(&b);
  return 0;
}
