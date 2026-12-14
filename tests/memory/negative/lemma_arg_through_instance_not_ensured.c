// expect: error check @ L42
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_arg_through_instance.c
// Pins: 0074 item 16 (d): the passed value equals the instance's value after the call only because the lemma ensures it; with `ensures nodes(n)` alone the caller's `check node_values(n) == before` fails at its line (one error: the call's own rows hold, the instance is held and returned)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one error, category `check` at the marked line (the lemma no longer ensures the instance's value after the call (`ensures nodes(n)` only), so the value after the call is unrelated to the value passed before it). UNSURE: that a getter over the instance given back is not the getter over the instance passed (a fresh value after a call that only promises the instance), as for a function that takes and returns a list; if Silicon proves the check the twin is vacuous and the finding is for the orchestrator. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_ENSURES(nodes(n))
{
})

void use_values([[maybe_unused]] struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_GHOST(cerastes_seq(int) before = node_values(n));
  CERASTES_GHOST(keep_values(n, node_values(n)));
  CERASTES_CHECK(node_values(n) == before);  // <- here
}
