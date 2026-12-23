// expect: error permission @ L73
// mode: c23, c++20
// twin: tests/memory/pred_place_pop.c
// Pins: hazard 4: the node is freed and the cell keeps it
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
// Corrected (question 160): the C++ front end warns that `rest` is set and never used: the unused local is gone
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

int pop(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && 0 < nodes_count(*n))
    CERASTES_ENSURES(r, cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) - 1)
{
  struct node *first = *n;
  CERASTES_UNFOLD(nodes(first));
  int value = first->value;

  free(first);

  return value;  // <- here
}

void check_count_0(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 0)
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
  int a = pop(&h->head);
  int b = pop(&h->head);
  check_count_0(&h->head);
  (void)a;
  (void)b;
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
