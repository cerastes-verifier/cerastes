// expect: error check @ L74
// mode: c23, c++20
// twin: tests/memory/pred_place_measure_count.c
// Pins: vacuity: the state after the recursive call is feasible
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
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

void push(struct node **n, int value)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  struct node *first = *n;
  m->next = first;
  m->value = value;
  *n = m;
  CERASTES_FOLD(nodes(m));
}

void increment_all(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)))
    CERASTES_DECREASES(nodes_count(*n))
{
  struct node *first = *n;
  if (first != NULL) {
    CERASTES_UNFOLD(nodes(first));
    if (first->value < INT_MAX) {
      first->value = first->value + 1;
    }
    increment_all(&first->next);
    CERASTES_CHECK(false);  // <- here
    CERASTES_FOLD(nodes(first));
  }
}

void check_count_2(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 2)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->head = NULL;
  h->tag = 7;
  CERASTES_FOLD(nodes(NULL));
  push(&h->head, 1);
  push(&h->head, 2);
  increment_all(&h->head);
  check_count_2(&h->head);
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
