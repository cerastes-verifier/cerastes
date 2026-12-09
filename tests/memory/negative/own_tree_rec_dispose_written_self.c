// expect: error termination @ L22
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose_written.c
// Pins: 0073 item 10 (the written measure does not descend): `CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))` over a function that calls itself on `t` after the `unfold`: one `termination` at the call, as the implied form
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
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    t->value = 0;
    tree_spin(t);  // <- here
  }
}
