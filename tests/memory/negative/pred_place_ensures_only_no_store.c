// expect: error permission @ L54
// expect: error permission @ L54
// mode: c23, c++20
// twin: tests/memory/pred_place_ensures_only.c
// Pins: hazard 4: an instance is folded and the cell is not written: the value at return is not its argument
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
// Corrected (question 160): two rows fail: the separation row (the unwritten cell may point into its own block) and the held row; this is the one program found that reads the separation row at a return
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

void init_empty(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 0)
{
  CERASTES_FOLD(nodes(NULL));
}  // <- here

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->head = NULL;
  init_empty(&h->head);
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
