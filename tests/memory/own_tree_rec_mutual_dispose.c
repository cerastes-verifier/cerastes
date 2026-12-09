// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 10 (a recursion CYCLE of two functions over one tree predicate, as (F)'s disposers): both functions take the implied instance measure (one instance each, over a bare parameter); each call into the cycle is on a child of the open node, so the nested fact meets Silicon's check; the forward declaration carries the contract of the later definition
// Pre-registered from record 0073 item 10 and port.md (F)'s disposers, before any run; verifies in both modes (UNSURE: the implied measure of a function first seen as a bodiless declaration)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose_odd(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t));

void tree_dispose_even(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose_odd(t->left);
    tree_dispose_odd(t->right);
    free(t);
  }
}

void tree_dispose_odd(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose_even(t->left);
    tree_dispose_even(t->right);
    free(t);
  }
}
