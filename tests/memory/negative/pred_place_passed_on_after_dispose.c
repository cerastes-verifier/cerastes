// expect: error permission @ L61
// mode: c23, c++20
// twin: tests/memory/pred_place_passed_on.c
// Pins: hazard 4: the list the cell points to was disposed; the call asks its instance
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
// Corrected (question 160): `nodes(*&*n)` left for pred_place_starred*.c (C folds it to the node of `*n`, C++ keeps it)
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

void twice(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  struct node *old = *n;
  nodes_dispose(old);
  keep(n);  // <- here
}

void keep_tagged(int tag, struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && tag == 7)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)tag;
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
  twice(&h->head);
  struct node **pp = &h->head;
  keep(pp);
  int tag = h->tag;
  keep_tagged(tag, &h->head);
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
