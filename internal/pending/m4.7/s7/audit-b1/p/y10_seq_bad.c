//
//
// mode: c23, c++20
// Pins: `push` with a sequence getter over the place: the old value's `_concat`, a sequence length in `requires`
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

void check_content(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && node_values(*n) == cerastes_seq_of(int, 2, 1))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

int main(void)
{ struct node *head = NULL; CERASTES_FOLD(nodes(head)); int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= 2 && (i == 0 ? node_values(head) == cerastes_seq_empty(int) : i == 1 ? node_values(head) == cerastes_seq_of(int, 5) : node_values(head) == cerastes_seq_of(int, 5, 6))) CERASTES_DECREASES(2 - i)
  while (i < 2) { push(&head, 5 + i); ++i; }
  struct node *h = head; CERASTES_CHECK(node_values(h) == cerastes_seq_of(int, 5, 6)); nodes_dispose(head); return 0; }
