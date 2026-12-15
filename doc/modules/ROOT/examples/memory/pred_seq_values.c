// expect: verified
// expect: native-ok
// mode: c23, c++20
// A predicate whose body bounds the length of the rest of the list, so that a push can state its bound, and a function whose measure is the length of the list's values.
// Derived from tests/memory/pred_seq_clause_len.c and pred_seq_measure_function.c.
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

// tag::predicate[]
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
}
// end::predicate[]

// tag::cons[]
struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && cerastes_seq_len(node_values(rest)) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && node_values(r) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(node_values(rest))))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}
// end::cons[]

// tag::measure[]
void nodes_free_rec(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_free_rec(next);
  }
}
// end::measure[]
