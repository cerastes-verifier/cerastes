// expect: error postcondition @ L49
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_nodes_count_values.c
// Pins: 0074 item 18: without the recursive call the equation `nodes_count(n) == len(node_values(n))` is not provable for the tail after the `fold` (one error at the lemma's closing brace)
// Pre-registered from record 0074 (Part L), before any run: one error, category `postcondition` at the marked line (the recursive call (the induction hypothesis for the tail) is replaced by a check). UNSURE: the category `postcondition` (the failing row is the lemma's `ensures` equation, a pure conjunct, not the instance); the `check` is a getter application over the held tail instance (item 17). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    if (next != NULL) { CERASTES_CHECK(nodes_count(next) >= 0); }
  }
  CERASTES_FOLD(nodes(n));
})  // <- here

void use_count([[maybe_unused]] struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_GHOST(nodes_count_is_length(n));
  CERASTES_CHECK(0 <= nodes_count(n) && nodes_count(n) == cerastes_seq_len(node_values(n)));
}
