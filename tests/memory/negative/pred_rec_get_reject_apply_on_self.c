// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8 (the non-decreasing form, unwritable in C: S57 (b), `s57_b_self_apply_fail.vpr` is the Viper twin): a getter applied to its own parameter `p`, not to the nested instance's argument
// Pre-registered from record 0070 item 8, before any run; one rejection: `unsupported_annotation` at the application (the reader allows an application of `g` only on `p->m`, so a getter that does not decrease cannot be written: Invariant 2's must-fail test of the measure is this pin and the `.vpr` twin)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count_self(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count_self(n));  // <- here
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
