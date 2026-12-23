// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: item 13's form in `requires` and `ensures`; a caller passes `&h->head` for an empty list and for a list of one node (items 15, 16)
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

void keep(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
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
  struct node *first = (struct node *)malloc(sizeof(struct node));
  if (first == NULL) {
    abort();
  }
  keep(&h->head);
  first->next = NULL;
  first->value = 1;
  struct node *empty = h->head;
  nodes_dispose(empty);
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(first));
  h->head = first;
  keep(&h->head);
  CERASTES_CHECK(h->tag == 7);
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
