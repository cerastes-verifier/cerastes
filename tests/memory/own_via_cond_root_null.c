// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19: the null test of the chain's own root is left out of the condition (the guard says it already) and the test of the link reads memory
// and is dropped: nothing is left, so the program keeps item 18's text byte for byte
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; verifies in both modes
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
  return n != NULL && n->next != NULL && n->next->value > 0;
}
