// retired in Commit 2 (owner, Q-B1): record 0070 item 8 builds this getter (`nodes_first`, was L34)
// retired in Commit 2 (owner, Q-B1): record 0070 item 8 builds this getter (`stack_first`, was L40)
// expect: rejected cerastes-pure_function @ L53
// expect: rejected cerastes-unsupported_annotation @ L58
// mode: c23, c++20
// twin: tests/memory/pred_rec_stack.c
// Pins: 0070 item 8 (the getters named for Part B of M4.5f2; the direct form over a predicate that nests an instance is M8, no consumer in the row): the direct form `cerastes_unfolding` over a predicate that nests an instance (`stack_direct`, home M8), and a getter whose `requires` holds a plain predicate while its body unfolds a nullable one (`one_unfolds_nodes`: tag `pure_function` at the `return`). `nodes_first` and `stack_first` (getters whose `requires` holds a nullable or a nesting predicate) were retired in place in Commit 2: item 8 builds them
// Pre-registered from audit A (probe: the tool's own refusals before the fixes, first run decides the tag); two rejections remain (L53 and L58); the cases at L34 and L40 are retired in place, their lines kept as comments so no `expect:` line moves
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

// retired in Commit 2 (owner, Q-B1): `nodes_first` was here
// CERASTES_PURE int nodes_first(struct node *n)
//     CERASTES_REQUIRES(nodes(n))
// {
//   return cerastes_unfolding(nodes(n), n->value);
// }
//
// CERASTES_PURE int stack_first(struct stack *s)
//     CERASTES_REQUIRES(stack(s))
// {
//   return cerastes_unfolding(stack(s), 0);
// }
CERASTES_PREDICATE bool one(struct node *n)
{
  return cerastes_owns_block(n);
}

CERASTES_PURE int one_unfolds_nodes(struct node *n)
    CERASTES_REQUIRES(one(n))
{
  return cerastes_unfolding(nodes(n), 1);  // <- here
}

void stack_direct(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && cerastes_unfolding(stack(s), 0) == 0)  // <- here
{
  (void)s;
}
