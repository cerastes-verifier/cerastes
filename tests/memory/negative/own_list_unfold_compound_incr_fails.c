// expect: error overflow @ L18
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_compound.c
// Pins: 0071 item 6, a post-increment on `n->value` as the first use of `n`: the `unfold` is inserted before it, so the statement reads the cell (the value is any `int`) and fails for its own reason, an `overflow` (a `permission` error at the read would mean no `unfold` was inserted): one `overflow` error
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `overflow` at the statement
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_incr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value++;  // <- here
}
