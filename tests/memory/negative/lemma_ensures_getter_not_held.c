// expect: error permission @ L33
// expect: error permission @ L35
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_arg_through_instance.c
// Pins: 0074 item 17 (the held row) in a lemma's contract: the lemma's `ensures` reads `node_values(n)` and its `requires` does not hold `nodes(n)` (two errors for the one cause, as for an ordinary function's contract: the contract's well-formedness row at the `ensures` line and the `ensures` exhaled at the lemma's closing brace)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `permission` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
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

CERASTES_LEMMA(void forget_held(struct node *n)
    CERASTES_REQUIRES(1 == 1)
    CERASTES_ENSURES(0 <= cerastes_seq_len(node_values(n)))  // <- here
{
})  // <- here2
