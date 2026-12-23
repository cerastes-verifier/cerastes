// The filter over a plain pointer with the value sequence as the getter (the port's form, question 712).
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

bool keep(int x) CERASTES_REQUIRES(true);

struct node *filter(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r) && cerastes_seq_len(node_values(r)) <= cerastes_seq_len(cerastes_old_value(node_values(n))))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    bool k = keep(n->value);
    if (k) {
      struct node *next = n->next;
      struct node *rest = filter(next);
      n->next = rest;
      CERASTES_FOLD(nodes(n));
      return n;
    } else {
      struct node *next = n->next;
      free(n);
      return filter(next);
    }
  }
  CERASTES_FOLD(nodes(n));
  return n;
}
