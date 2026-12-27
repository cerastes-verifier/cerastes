// expect: error null-dereference @ L24
// mode: c23, c++20
// twin: tests/memory/own_via_cond_root_null.c
// Pins: 0073 item 19: the test of the link removed beside the root's null test: the link may be null
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; 1 error(s): `null-dereference` at the marked line
// A written step of another list `o` stands before the read: without one no step has a condition (0073 item 19, 'Where', question 1738)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int no_flag(struct node *o, struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  return n != NULL && n->next->value > 0;  // <- here
}
