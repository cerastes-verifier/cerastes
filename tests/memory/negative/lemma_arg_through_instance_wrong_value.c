// expect: error precondition @ L40
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_arg_through_instance.c
// Pins: 0074 item 16 (d) and item 18 (the requires row of a call at the ghost statement, over an instance and a getter): the lemma `requires nodes(n) && vs == node_values(n)`, and the caller passes the EMPTY sequence for `vs` (one error at the call: the equation with the instance's value is not known)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `precondition` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

CERASTES_LEMMA(void keep_values(struct node *n, cerastes_seq(int) vs)
    CERASTES_REQUIRES(nodes(n) && vs == node_values(n))
    CERASTES_ENSURES(nodes(n) && node_values(n) == vs)
{
})

void use_values([[maybe_unused]] struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_GHOST(keep_values(n, cerastes_seq_empty(int)));  // <- here
}
