// expect: error permission @ L96
// mode: c23, c++20
// twin: tests/memory/pred_place_two_append.c
// Pins: hazard 2: two cells that hold one non-null list, held once
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
// two: a second instance in one contract (a commit after Part N1's first)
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

void append(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b) && nodes(*a) && nodes(*b) && 0 <= nodes_count(*a) && 0 <= nodes_count(*b) && nodes_count(*a) <= INT_MAX - nodes_count(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b) && nodes(*a) && nodes(*b) && nodes_count(*b) == 0 && nodes_count(*a) == cerastes_old_value(nodes_count(*a)) + cerastes_old_value(nodes_count(*b)))
    CERASTES_DECREASES(nodes_count(*a))
{
  struct node *first = *a;
  if (first == NULL) {
    *a = *b;
    *b = NULL;
  } else {
    CERASTES_UNFOLD(nodes(first));
    append(&first->next, b);
    CERASTES_FOLD(nodes(first));
  }
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  struct holder *k = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL || k == NULL) {
    abort();
  }
  h->head = NULL;
  k->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
  append(&h->head, &k->head);
  push(&h->head, 1);
  struct node *shared = h->head;
  struct node *empty = k->head;
  nodes_dispose(empty);
  k->head = shared;
  append(&h->head, &k->head);  // <- here
  struct node *x = h->head;
  nodes_dispose(x);
  struct node *y = k->head;
  nodes_dispose(y);
  free(h);
  free(k);
  return 0;
}
