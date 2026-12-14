// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 16 to 18 (S60 (d) `nodes_unroll`'s shape: unfold, a local, the recursive call, fold): a lemma over a predicate that relates two getters of one instance, the integer getter `nodes_count` and the sequence getter `node_values` (`count == len(values)`), proved by induction on the list; the instance goes in and comes out (`requires nodes(n)`, `ensures nodes(n)`); the call gives a caller the equation (a getter application in a `check`, item 17)
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_nodes_no_call.c, lemma_nodes_no_fold.c, lemma_nodes_no_recursive_call.c). UNSURE: (a) two getters over one predicate (a value clause uses one of them) read together; (b) the measure `cerastes_seq_len(node_values(n))` (S60's) on a lemma method, with the instance held at the recursive call; (c) `nodes_count(n) == cerastes_seq_len(...)` compares an int with a `size_t`: the conversion row (`0 <= nodes_count(n)`) from the getter's `ensures`. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

CERASTES_LEMMA(void nodes_count_is_length(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) && 0 <= nodes_count(n) && nodes_count(n) == cerastes_seq_len(node_values(n)))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    nodes_count_is_length(next);
  }
  CERASTES_FOLD(nodes(n));
})

void use_count([[maybe_unused]] struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_GHOST(nodes_count_is_length(n));
  CERASTES_CHECK(0 <= nodes_count(n) && nodes_count(n) == cerastes_seq_len(node_values(n)));
}
