// expect: error check @ L56
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_nodes_count_values.c
// Pins: 0074 items 17 and 18 (the call gives the caller the equation): without the call the `check` relating the two getters fails (one error at the `check`)
// Pre-registered from record 0074 (Part L), before any run: one error, category `check` at the marked line (the lemma call is replaced by a check that holds, so the equation of the two getters is unknown for a symbolic list). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_CHECK(nodes_count(n) >= 0);
  CERASTES_CHECK(0 <= nodes_count(n) && nodes_count(n) == cerastes_seq_len(node_values(n)));  // <- here
}
