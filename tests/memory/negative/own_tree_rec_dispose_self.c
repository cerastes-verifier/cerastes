// expect: error termination @ L21
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10 and S59 (r) (`tree_self`): a recursive call on `t` itself after the `unfold` (the node is written first): the fold on demand makes a new unit over `t`, which is not smaller than the entry value: one `termination` at the call ("the recursion through this call to `tree_spin` may not terminate: the tree `t` owns may not get smaller", a note at the measure); no explicit row of record 0021 item 4 stands behind it, Silicon's check alone
// Pre-registered from record 0073 item 10, before any run; one error First-run correction (question 160): the run showed EDG's C++ warning #550-D (a variable set but never used, which `(void)` does not silence in that mode); the read `int x = ...; (void)x;` became the write `t->value = 0;` (or `n->value = 0;`), one line instead of two, and the expect line's number moved with the edited program (same statement, same tag).
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_spin(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    t->value = 0;
    tree_spin(t);  // <- here
  }
}
