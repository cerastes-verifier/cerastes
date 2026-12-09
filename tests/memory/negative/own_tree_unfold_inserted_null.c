// expect: error null-dereference @ L19
// mode: c23, c++20
// twin: tests/memory/own_tree_unfold_inserted.c
// Pins: 0073 item 9 (the guard of the inserted `unfold`): `tree_value_of` of a tree that may be empty (the `requires` drops `t != NULL`): the guarded `unfold` does not run for a null `t`, so `t->value` is the user's `null-dereference`, one error at the read
// Pre-registered from record 0073 item 9 by the pattern of own_list_stack_pop_maybe_empty.c, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_value_of(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  return t->value;  // <- here
}
