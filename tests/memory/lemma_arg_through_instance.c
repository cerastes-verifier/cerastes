// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (d) (an argument that reads through the instance the lemma consumes): the call `keep_values(n, node_values(n))` passes the sequence getter of the very instance the lemma takes (`requires nodes(n) && vs == node_values(n)`); the lemma's `ensures nodes(n) && node_values(n) == vs` relates the passed value to the instance's value after the call, so the caller, which saved the value in the ghost local `before`, knows the list's values are unchanged
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: verifies in both modes (twins: lemma_arg_through_instance_not_ensured.c). UNSURE: (a) a getter application after the instance in one `requires` conjunction, and a sequence-typed parameter equated with it; (b) the argument `node_values(n)` is read at the call, before the instance is consumed (the argument's rows at the ghost statement's line), and `vs` in the `ensures` is that pre-call value; (c) an empty lemma body keeps the instance, and `node_values(n) == vs` in the `ensures` follows because the post-call instance is the one the lemma was given, and nothing in the lemma changes it; (d) the ghost initializer `before = node_values(n)` is a getter in a ghost initializer (item 17). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_GHOST(cerastes_seq(int) before = node_values(n));
  CERASTES_GHOST(keep_values(n, node_values(n)));
  CERASTES_CHECK(node_values(n) == before);
}
