// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/pred_rec_fold_null.c
// Pins: 0070 item 6 (`unfold`: the instance held; a null pointer is not an instance until folded)
// Pre-registered from record 0070 item 6, before any run; one error: `permission` at `unfold nodes(z)`: `z` is NULL and `nodes(NULL)` was never folded
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void fold_null_constant(struct node *n)
    CERASTES_REQUIRES(n == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  CERASTES_UNFOLD(nodes(n));
  (void)n;
}

void fold_null_local(struct node *z)
    CERASTES_REQUIRES(z == NULL)
{
  CERASTES_UNFOLD(nodes(z));  // <- here
  (void)z;
}
