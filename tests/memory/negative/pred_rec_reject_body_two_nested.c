// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a second nested instance in a body (a tree: `tree(t->left) && tree(t->right)`): tag `predicate` at the predicate, once
// Pre-registered from record 0070 item 1, before any run; one rejection: `predicate` at the predicate (item 1 admits at most one nested instance)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  struct tree *left;
  struct tree *right;
};

CERASTES_PREDICATE bool tree(struct tree *t)  // <- here
{
  return t == NULL || (cerastes_owns_block(t) && tree(t->left) && tree(t->right));
}

void use(struct tree *t)
    CERASTES_REQUIRES(tree(t))
{
  (void)t;
}
