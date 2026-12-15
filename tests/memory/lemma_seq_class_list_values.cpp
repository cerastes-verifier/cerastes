// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 12 and 16 (Audit X2 should-fix 1): `tests/memory/lemma_nodes_count_values.c` read as C++20 with a class local in its lemma (`cerastes::seq<int> one = cerastes::seq<int>(1); cerastes::seq<int> two = one;` and a check on `two.size()`), in a lemma that also reads the struct's field `n->next` (a struct pointer parameter): a class variable beside a field access must not be refused
// Pre-registered from record 0074 item 12 and Audit X2 should-fix 1 (session 6), before any run: verifies (twin: negative/lemma_seq_class_list_values_wrong.cpp). The frozen/x5 binary refuses it (`the address of the local "one" is taken`, the field access beside a class variable); the fix is pending. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    cerastes::seq<int> one = cerastes::seq<int>(1);
    cerastes::seq<int> two = one;
    CERASTES_CHECK(two.size() == 1);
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
