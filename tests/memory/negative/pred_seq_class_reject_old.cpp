// expect: rejected cerastes-sequence @ L32
// expect: native-ok
// mode: c++20
// twin: tests/memory/pred_seq_class_push.cpp
// Pins: 0074 item 12 (home M7, the spelling of an entry value of a class-valued getter application is `cerastes_old_value` in both languages): `cerastes::old(node_values(n))` binds a reference to a temporary holding the getter's value, and is refused
// Pre-registered from record 0074 (Part X), before any run: one rejection at the `ensures` line, `unsupported_expression` (edg-backend-x report 1 section 7.4: "the existing text of `old_call`"). UNSURE: the tag (`unsupported_annotation_expression` is what the same call over an `int` getter gives today: build/m4.5f3/s6/test-mutator-x/probes/old_int.cpp, `an expression of kind enk_temp_init`), a question-160 correction with the reason. Corrected after the first look at the frozen reader (question 160), reason: the orchestrator ruled the reader's tag: cerastes::old of a sequence is refused as sequence with its own text
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes::seq<int> node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes::seq<int>() : cerastes::seq<int>(n->value) + node_values(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void touch([[maybe_unused]] struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && node_values(n) == cerastes::old(node_values(n)))  // <- here
{
}
