// expect: error termination @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_rec_dispose_written.c
// Pins: 0073 item 10 for a list node (the written measure does not descend): `CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))` over a function that calls itself on `n` after the `unfold`: one `termination` at the call
// Pre-registered from record 0073 item 10, before any run; one error First-run correction (question 160): the run showed EDG's C++ warning #550-D (a variable set but never used, which `(void)` does not silence in that mode); the read `int x = ...; (void)x;` became the write `t->value = 0;` (or `n->value = 0;`), one line instead of two, and the expect line's number moved with the edited program (same statement, same tag).
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_spin(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
{
  if (n != NULL) {
    n->value = 0;
    nodes_spin(n);  // <- here
  }
}
