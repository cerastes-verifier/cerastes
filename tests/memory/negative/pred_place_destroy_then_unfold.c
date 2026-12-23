// expect: error permission @ L76
// mode: c23, c++20
// twin: tests/memory/pred_place_create_destroy.c
// Written from question 802 after the build (il-analyst-f); the lines are from its output, not pre-registered
// Pins: the caller unfolds the instance of the cell's value after the destroy took it
// Corrected (question 160): the front end warns that `p` is never used (a use in a ghost statement does not count)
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
  *n = NULL;
  CERASTES_FOLD(nodes(NULL));
}

void destroy(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *old = *n;
  nodes_dispose(old);
  *n = NULL;
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->head = NULL;
  init_empty(&h->head);
  destroy(&h->head);
  CERASTES_CHECK(h->head == NULL);
  struct node *p = h->head; (void)(p != NULL);
  CERASTES_UNFOLD(nodes(p));  // <- here
  free(h);
  return 0;
}
