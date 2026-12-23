// expect: error check @ L83
// mode: c23, c++20
// twin: tests/memory/pred_place_filter.c
// Pins: a value of the cell kept across the recursive call
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
// Corrected (question 160): the kept value is `next == NULL`, read before the node is freed: `*n == next` read two dead pointers (`lifetime`, `pointer-comparison`) beside the `check`
// Corrected (question 160): the kept value is `next == NULL`, read before the node is freed (`*n == next` read two dead pointers beside the `check`); it is read once in code, for the front end's unused-variable warning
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
      struct node *next = node->next; bool was_empty = next == NULL; (void)(was_empty ? 1 : 0);
      free(node);
      *n = next;
      nodes_filter(n, p);
      CERASTES_CHECK((*n == NULL) == was_empty);  // <- here
    }
  }
}

bool is_even(int x)
{
  return x % 2 == 0;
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
  nodes_filter(&h->head, is_even);
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
