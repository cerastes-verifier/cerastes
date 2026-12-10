#include "cand_a.h"
#include <stddef.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int)
                                               : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PURE cerastes_seq(int) seq_reverse(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? s
                                  : cerastes_seq_concat(seq_reverse(cerastes_seq_drop(s, 1)), cerastes_seq_of(int, cerastes_seq_at(s, 0)));
}

struct node *list_reverse(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r) && node_values(r) == seq_reverse(cerastes_old_value(node_values(n))))
{
  struct node *m = NULL;
  CERASTES_GHOST(cerastes_seq(int) done = cerastes_seq_empty(int));
  CERASTES_FOLD(nodes(m));
  CERASTES_INVARIANT(nodes(n) && nodes(m) && done == node_values(m) &&
                     seq_reverse(cerastes_old_value(node_values(n))) == cerastes_seq_concat(seq_reverse(node_values(n)), node_values(m)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    CERASTES_GHOST(done = cerastes_seq_concat(cerastes_seq_of(int, n->value), done));
    n->next = m;
    m = n;
    n = next;
    CERASTES_FOLD(nodes(m));
  }
  return m;
}
