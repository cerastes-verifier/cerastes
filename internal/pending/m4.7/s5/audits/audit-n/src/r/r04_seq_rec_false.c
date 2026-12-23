// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a sequence length of a getter over the place as the measure and in `ensures`; the old value of the sequence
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

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

void push(struct node **n, int value)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && cerastes_seq_len(node_values(*n)) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && node_values(*n) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(node_values(*n))))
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

void zero_all(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && cerastes_seq_len(node_values(*n)) == cerastes_seq_len(cerastes_old_value(node_values(*n))))
    CERASTES_DECREASES(cerastes_seq_len(node_values(*n)))
{
  struct node *first = *n;
  if (first != NULL) {
    CERASTES_UNFOLD(nodes(first));
    first->value = 0;
    zero_all(&first->next);
    CERASTES_CHECK(1 == 0); // WRONG check
    CERASTES_FOLD(nodes(first));
  }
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
  zero_all(&h->head);
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
