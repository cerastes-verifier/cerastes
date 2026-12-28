// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): this file's own contracts with `cerastes_old`, `cerastes_whole` and `cerastes_seq` over its own typedef and structure
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
#include "headers/own_text_structure_any.h"

typedef int count_t;

struct node {
  struct node *next;
  count_t value;
};

struct box {
  count_t n;
};

int any_value(void)
{
  return 1;
}

void box_bump(struct box *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->n < 10)
    CERASTES_ENSURES(cerastes_owns(*b) && b->n == cerastes_old(b->n) + 1)
{
  b->n = b->n + 1;
}

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(count_t) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(count_t) : cerastes_seq_concat(cerastes_seq_of(count_t, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void nodes_walk(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head) && node_values(head) == cerastes_old_value(node_values(head)))
{
  struct node *n = head;
  CERASTES_GHOST(cerastes_seq(count_t) done = cerastes_seq_empty(count_t));
  CERASTES_INVARIANT(nodes(n) && cerastes_seq_concat(done, node_values(n)) == cerastes_old_value(node_values(head)))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS(true, cerastes_whole(node_values(n)) == cerastes_seq_concat(done, node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    count_t v = n->value; (void)v;
    CERASTES_GHOST(done = cerastes_seq_concat(done, cerastes_seq_of(count_t, v)));
    n = n->next;
  }
}

int main(void)
{
  struct box b = {0};
  box_bump(&b);
  CERASTES_CHECK(b.n == 1);
  return 0;
}
