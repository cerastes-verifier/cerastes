// The filter over a plain pointer that returns the new head (accepted today): the source of the emitted form.
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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

bool keep(int x) CERASTES_REQUIRES(true);

struct node *filter(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) <= cerastes_old_value(nodes_count(n)))
    CERASTES_DECREASES(nodes_count(n))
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
