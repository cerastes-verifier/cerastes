// expect: error leak @ L85
// mode: c23, c++20
// twin: tests/memory/pred_place_loop_unnamed_return.c
// Pins: the framed list is lost at the `return` in the loop (the path through the loop's end disposes it)
// Pre-registered from record 0076 item 23 before Part B2's code; an outcome is a prediction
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

void drain_until(struct node **n, struct node *other, int stop)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes(other))
    CERASTES_ENSURES(cerastes_owns(*n))
{
  CERASTES_INVARIANT(nodes(other))
  CERASTES_DECREASES(nodes_count(other))
  while (other != NULL) {
    CERASTES_UNFOLD(nodes(other));
    struct node *next = other->next;
    int v = other->value;
    free(other);
    other = next;
    if (v == stop) {
      nodes_dispose(other);
      return;
    }
  }
  CERASTES_UNFOLD(nodes(other));
  dispose_ref(n);
}  // <- here

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *b = NULL;
  CERASTES_FOLD(nodes(b));
  push(&b, 1);
  drain_until(&a, b, 1);
  return 0;
}
